/*
 *  Entropy accumulator implementation
 *
 *  Copyright The Mbed TLS Contributors
 *  SPDX-License-Identifier: Apache-2.0
 *
 *  Licensed under the Apache License, Version 2.0 (the "License"); you may
 *  not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 *  WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#include "common.h"

#include "psa/crypto.h"
#include "cc3xx_psa_entropy.h"
#include "cc3xx_internal_trng.h"
#include "cc3xx_psa_hash.h"
#include "cc3xx_crypto_primitives.h"
#include "cc3xx.h"
#include "cc_pal_mem.h"
#include <string.h>

#define ENTROPY_MAX_LOOP    256     /**< Maximum amount to loop before error */

psa_status_t cc3xx_entropy_init( cc3xx_entropy_context *ctx )
{
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;
    ctx->source_count = 0;
    memset( ctx->source, 0, sizeof( ctx->source ) );

    ctx->accumulator_started = 0;

    status = cc3xx_hash_setup(&ctx->accumulator, PSA_ALG_SHA_256);
    if(status != PSA_SUCCESS){
        return status;
    }

/* Reminder: Update ENTROPY_HAVE_STRONG in the test files
 *           when adding more strong entropy sources here. */

    return cc3xx_entropy_add_source( ctx, cc3xx_hardware_poll,
                                     CC3XX_ENTROPY_MIN_HARDWARE,
                                     CC3XX_ENTROPY_SOURCE_STRONG );
}

void cc3xx_entropy_free( cc3xx_entropy_context *ctx )
{
    /* If the context was already free, don't call free() again.
     * This is important for mutexes which don't allow double-free. */
    if( ctx->accumulator_started == -1 )
        return;

    cc3xx_hash_abort(&ctx->accumulator);

    ctx->source_count = 0;
    CC_PalMemSetZero( ctx->source, sizeof( ctx->source ) );
    ctx->accumulator_started = -1;
}


psa_status_t cc3xx_entropy_add_source( cc3xx_entropy_context *ctx,
                              cc3xx_entropy_f_source_ptr f_source,
                              size_t threshold, int strong )
{
    int idx;
    psa_status_t status = PSA_SUCCESS;

    idx = ctx->source_count;
    if( idx >= CC3XX_ENTROPY_MAX_SOURCES )
    {
        status = PSA_ERROR_GENERIC_ERROR;
        goto exit;
    }

    ctx->source[idx].f_source  = f_source;
    ctx->source[idx].threshold = threshold;
    ctx->source[idx].strong    = strong;

    ctx->source_count++;

exit:
    return status;
}

/*
 * Entropy accumulator update
 */
static psa_status_t entropy_update( cc3xx_entropy_context *ctx, unsigned char source_id,
                           const unsigned char *data, size_t len )
{
    unsigned char header[2];
    unsigned char tmp[CC3XX_ENTROPY_BLOCK_SIZE];
    size_t use_len = len;
    const unsigned char *p = data;
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;
    size_t hash_len;

    if( use_len > CC3XX_ENTROPY_BLOCK_SIZE )
    {
        status = cc3xx_hash_compute(PSA_ALG_SHA_256, data,
                                    len,
                                    tmp,
                                    CC3XX_ENTROPY_BLOCK_SIZE,
                                    &hash_len);
        if(status != PSA_SUCCESS){
            goto cleanup;
        }

        if(hash_len != CC3XX_ENTROPY_BLOCK_SIZE){
            status = PSA_ERROR_GENERIC_ERROR;
            goto cleanup;
        }

        p = tmp;
        use_len = CC3XX_ENTROPY_BLOCK_SIZE;
    }

    header[0] = source_id;
    header[1] = use_len & 0xFF;

    /*
     * Start the accumulator if this has not already happened. Note that
     * it is sufficient to start the accumulator here only because all calls to
     * gather entropy eventually execute this code.
     */
    if( ctx->accumulator_started == 0 &&
        ( status = cc3xx_hash_setup( &ctx->accumulator, PSA_ALG_SHA_256) ) != PSA_SUCCESS)
        goto cleanup;
    else
        ctx->accumulator_started = 1;
    if( ( status = cc3xx_hash_update( &ctx->accumulator, header, 2 ) ) != PSA_SUCCESS )
        goto cleanup;
    status = cc3xx_hash_update( &ctx->accumulator, p, use_len );

cleanup:
    CC_PalMemSetZero( tmp, sizeof( tmp ) );

    return( status );
}

psa_status_t cc3xx_entropy_update_manual( cc3xx_entropy_context *ctx,
                           const unsigned char *data, size_t len )
{
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;

    status = entropy_update( ctx, CC3XX_ENTROPY_MAX_SOURCES, data, len );

    return( status );
}

/*
 * Run through the different sources to add entropy to our accumulator
 */
static psa_status_t entropy_gather_internal( cc3xx_entropy_context *ctx )
{
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;
    int i;
    int have_one_strong = 0;
    unsigned char buf[CC3XX_ENTROPY_MAX_GATHER];
    size_t olen;

    if( ctx->source_count == 0 )
        return( PSA_ERROR_GENERIC_ERROR );

    /*
     * Run through our entropy sources
     */
    for( i = 0; i < ctx->source_count; i++ )
    {
        if( ctx->source[i].strong == CC3XX_ENTROPY_SOURCE_STRONG ){
            have_one_strong = 1;
        }

        olen = 0;
        status = ctx->source[i].f_source( buf, CC3XX_ENTROPY_MAX_GATHER, &olen );
        if( status != PSA_SUCCESS )
        {
            goto cleanup;
        }

        /*
         * Add if we actually gathered something
         */
        if( olen > 0 )
        {

            status = entropy_update( ctx, (unsigned char) i, buf, olen );
            if( status != PSA_SUCCESS )
            {
                goto cleanup;
            }
            ctx->source[i].size += olen;
        }
    }

    if( have_one_strong == 0 ){
        status = PSA_ERROR_GENERIC_ERROR;

    }

cleanup:
    CC_PalMemSetZero( buf, sizeof( buf ) );

    return( status );
}

int cc3xx_entropy_func( void *data, unsigned char *output, size_t len )
{
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;
    int count = 0, i, thresholds_reached;
    size_t strong_size;
    cc3xx_entropy_context *ctx = (cc3xx_entropy_context *) data;
    unsigned char buf[CC3XX_ENTROPY_BLOCK_SIZE];
    size_t hash_len;

    if( len > CC3XX_ENTROPY_BLOCK_SIZE)
        return( PSA_ERROR_GENERIC_ERROR );

    /*
     * Always gather extra entropy before a call
     */
    do
    {
        if( count++ > ENTROPY_MAX_LOOP )
        {
            status = PSA_ERROR_GENERIC_ERROR;
            goto exit;
        }

        if( ( status = entropy_gather_internal( ctx ) ) != 0 )
            goto exit;

        thresholds_reached = 1;
        strong_size = 0;
        for( i = 0; i < ctx->source_count; i++ )
        {
            if( ctx->source[i].size < ctx->source[i].threshold )
                thresholds_reached = 0;
            if( ctx->source[i].strong == CC3XX_ENTROPY_SOURCE_STRONG )
                strong_size += ctx->source[i].size;
        }
    }
    while( ! thresholds_reached || strong_size < CC3XX_ENTROPY_BLOCK_SIZE );

    CC_PalMemSetZero( buf, CC3XX_ENTROPY_BLOCK_SIZE );

    status = cc3xx_hash_finish(&ctx->accumulator, buf, CC3XX_ENTROPY_BLOCK_SIZE, &hash_len );
    if(status != PSA_SUCCESS){
        goto exit;
    }

    if( hash_len != CC3XX_ENTROPY_BLOCK_SIZE){
        status = PSA_ERROR_GENERIC_ERROR;
        goto exit;
    }

    /*
     * Reset accumulator and counters and recycle existing entropy
     */
    cc3xx_hash_abort( &ctx->accumulator );

    status = cc3xx_hash_setup(&ctx->accumulator, PSA_ALG_SHA_256);
    if(status != PSA_SUCCESS){
        goto exit;
    }

    status = cc3xx_hash_update( &ctx->accumulator, buf, CC3XX_ENTROPY_BLOCK_SIZE );
    if(status != PSA_SUCCESS){
        goto exit;
    }

    /*
     * Perform second SHA-256 on entropy
     */
    status = cc3xx_hash_compute(PSA_ALG_SHA_256,
                                buf,
                                CC3XX_ENTROPY_BLOCK_SIZE,
                                buf,
                                CC3XX_ENTROPY_BLOCK_SIZE,
                                &hash_len);

    if(status != PSA_SUCCESS){
        goto exit;
    }

    if( hash_len != CC3XX_ENTROPY_BLOCK_SIZE){
        status = PSA_ERROR_GENERIC_ERROR;
        goto exit;
    }

    for( i = 0; i < ctx->source_count; i++ )
        ctx->source[i].size = 0;

    CC_PalMemCopy(output, buf, len);

exit:
    CC_PalMemSetZero( buf, sizeof( buf ));

    return( status );
}