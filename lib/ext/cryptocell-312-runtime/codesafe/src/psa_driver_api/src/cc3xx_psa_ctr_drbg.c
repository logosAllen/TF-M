#include "cc3xx_internal_rsa_util.h"
#include "cc3xx_internal_asn1_util.h"
#include "cc3xx_psa_ctr_drbg.h"

#include "psa/crypto.h"
#include "cc_rsa_build.h"
#include "cc_rsa_types.h"
#include "cc_rsa_error.h"
#include "cc_rnd_error.h"
#include "cc_pal_mem.h"

//#include "cc_common.h"
#include <string.h>

/*
 *  CTR_DRBG implementation based on AES-256 (NIST SP 800-90)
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
/*
 *  The NIST SP 800-90 DRBGs are described in the following publication.
 *
 *  http://csrc.nist.gov/publications/nistpubs/800-90/SP800-90revised_March2007.pdf
 */


/*
 * CTR_DRBG context initialization
 */
void cc3xx_ctr_drbg_init( cc3xx_ctr_drbg_context *ctx )
{
    CC_PalMemSetZero( ctx, sizeof( cc3xx_ctr_drbg_context ) );
    /* Indicate that the entropy nonce length is not set explicitly.
     * See mbedtls_ctr_drbg_set_nonce_len(). */
    ctx->reseed_counter = -1;

}

int cc3xx_ctr_drbg_free( cc3xx_ctr_drbg_context *ctx )
{
    psa_status_t status;
    if( ctx == NULL ){
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    status = cc3xx_cipher_abort(&ctx->aes_ctx);
    if( status != PSA_SUCCESS ){
        return status;
    }

    CC_PalMemSetZero( ctx, sizeof( cc3xx_ctr_drbg_context ) );
    return PSA_SUCCESS;
}

void cc3xx_ctr_drbg_set_prediction_resistance( cc3xx_ctr_drbg_context *ctx,
                                               int resistance )
{
    ctx->prediction_resistance = resistance;
}

void cc3xx_ctr_drbg_set_entropy_len( cc3xx_ctr_drbg_context *ctx,
                                     size_t len )
{
    ctx->entropy_len = len;
}

int cc3xx_ctr_drbg_set_nonce_len( cc3xx_ctr_drbg_context *ctx,
                                           size_t len )
{
    /* If cc3xx_ctr_drbg_seed() has already been called, it's
     * too late. Return the error code that's closest to making sense. */
    if( ctx->f_entropy != NULL ){
        return( PSA_ERROR_INVALID_ARGUMENT );
    }

    if( len > CC3XX_CTR_DRBG_MAX_SEED_INPUT ){
        return( PSA_ERROR_INVALID_ARGUMENT );
    }

    /* For backward compatibility with Mbed TLS <= 2.19, store the
     * entropy nonce length in a field that already exists, but isn't
     * used until after the initial seeding. */
    /* Due to the capping of len above, the value fits in an int. */
    ctx->reseed_counter = (int) len;
    return( PSA_SUCCESS );
}

void cc3xx_ctr_drbg_set_reseed_interval( cc3xx_ctr_drbg_context *ctx,
                                         int interval )
{
    ctx->reseed_interval = interval;
}

static int block_cipher_df( unsigned char *output,
                                     const unsigned char *data, size_t data_len )
{
    /* Nordic added: buf changed to static to reduce stack usage */
    static unsigned char buf[CC3XX_CTR_DRBG_MAX_SEED_INPUT +
                             CC3XX_CTR_DRBG_BLOCKSIZE + 16];
    unsigned char tmp[CC3XX_CTR_DRBG_SEEDLEN];
    unsigned char key[CC3XX_CTR_DRBG_KEYSIZE];
    unsigned char chain[CC3XX_CTR_DRBG_BLOCKSIZE];
    unsigned char *p, *iv;
    psa_status_t status;
    int ret = 0;
    size_t output_len;
    psa_key_attributes_t psa_attr = PSA_KEY_ATTRIBUTES_INIT;

    psa_set_key_usage_flags(&psa_attr, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
    psa_set_key_lifetime(&psa_attr, PSA_KEY_LIFETIME_VOLATILE);
    psa_set_key_algorithm(&psa_attr, PSA_ALG_ECB_NO_PADDING);
    psa_set_key_type(&psa_attr, PSA_KEY_TYPE_AES);
    psa_set_key_bits(&psa_attr, 128);


    int i, j;
    size_t buf_len, use_len;

    if( data_len > CC3XX_CTR_DRBG_MAX_SEED_INPUT ){
        return( PSA_ERROR_INVALID_ARGUMENT );
    }

    CC_PalMemSetZero( buf, CC3XX_CTR_DRBG_MAX_SEED_INPUT +
                           CC3XX_CTR_DRBG_BLOCKSIZE + 16 );

    /*
     * Construct IV (16 bytes) and S in buffer
     * IV = Counter (in 32-bits) padded to 16 with zeroes
     * S = Length input string (in 32-bits) || Length of output (in 32-bits) ||
     *     data || 0x80
     *     (Total is padded to a multiple of 16-bytes with zeroes)
     */
    p = buf + CC3XX_CTR_DRBG_BLOCKSIZE;
    *p++ = ( data_len >> 24 ) & 0xff;
    *p++ = ( data_len >> 16 ) & 0xff;
    *p++ = ( data_len >> 8  ) & 0xff;
    *p++ = ( data_len       ) & 0xff;
    p += 3;
    *p++ = CC3XX_CTR_DRBG_SEEDLEN;
    CC_PalMemCopy( p, data, data_len );
    p[data_len] = 0x80;

    buf_len = CC3XX_CTR_DRBG_BLOCKSIZE + 8 + data_len + 1;

    for( i = 0; i < CC3XX_CTR_DRBG_KEYSIZE; i++ )
        key[i] = i;

    /*
     * Reduce data to MBEDTLS_CTR_DRBG_SEEDLEN bytes of data
     */
    for( j = 0; j < CC3XX_CTR_DRBG_SEEDLEN; j += CC3XX_CTR_DRBG_BLOCKSIZE )
    {
        p = buf;
        CC_PalMemSetZero(chain, CC3XX_CTR_DRBG_BLOCKSIZE);
        use_len = buf_len;

        while( use_len > 0 )
        {
            for( i = 0; i < CC3XX_CTR_DRBG_BLOCKSIZE; i++ ){
                chain[i] ^= p[i];
            }
            p += CC3XX_CTR_DRBG_BLOCKSIZE;
            use_len -= ( use_len >= CC3XX_CTR_DRBG_BLOCKSIZE ) ?
                                CC3XX_CTR_DRBG_BLOCKSIZE : use_len;


            status = cc3xx_psa_cipher_encrypt(&psa_attr,
                                              key,
                                              CC3XX_CTR_DRBG_KEYSIZE,
                                              PSA_ALG_ECB_NO_PADDING,
                                              chain,
                                              CC3XX_CTR_DRBG_BLOCKSIZE,
                                              chain,
                                              CC3XX_CTR_DRBG_BLOCKSIZE,
                                              &output_len);

            if( status != PSA_SUCCESS ){
                goto exit;
            }
        }

        CC_PalMemCopy( tmp + j, chain, CC3XX_CTR_DRBG_BLOCKSIZE );

        /*
         * Update IV
         */
        buf[3]++;
    }

    /*
     * Do final encryption with reduced data
     */
    iv = tmp + CC3XX_CTR_DRBG_KEYSIZE;
    p = output;

    for( j = 0; j < CC3XX_CTR_DRBG_SEEDLEN; j += CC3XX_CTR_DRBG_BLOCKSIZE )
    {
        status = cc3xx_psa_cipher_encrypt(&psa_attr,
                                          tmp,
                                          CC3XX_CTR_DRBG_KEYSIZE,
                                          PSA_ALG_ECB_NO_PADDING,
                                          iv,
                                          CC3XX_CTR_DRBG_BLOCKSIZE,
                                          iv,
                                          CC3XX_CTR_DRBG_BLOCKSIZE,
                                          &output_len);

        if( status != PSA_SUCCESS ){
            goto exit;
        }

        CC_PalMemCopy( p, iv, CC3XX_CTR_DRBG_BLOCKSIZE );
        p += CC3XX_CTR_DRBG_BLOCKSIZE;
    }
exit:
    /*
    * tidy up the stack
    */
    CC_PalMemSetZero( buf, sizeof( buf ) );
    CC_PalMemSetZero( tmp, sizeof( tmp ) );
    CC_PalMemSetZero( key, sizeof( key ) );
    CC_PalMemSetZero( chain, sizeof( chain ) );
    if( status != PSA_SUCCESS )
    {
        /*
        * wipe partial seed from memory
        */
        CC_PalMemSetZero( output, CC3XX_CTR_DRBG_SEEDLEN );
    }

    return( status );
}

/* CTR_DRBG_Update (SP 800-90A &sect;10.2.1.2)
 * ctr_drbg_update_internal(ctx, provided_data)
 * implements
 * CTR_DRBG_Update(provided_data, Key, V)
 * with inputs and outputs
 *   ctx->aes_ctx = Key
 *   ctx->counter = V
 */
static int ctr_drbg_update_internal( cc3xx_ctr_drbg_context *ctx,
                                     const unsigned char data[CC3XX_CTR_DRBG_SEEDLEN] )
{
    unsigned char tmp[CC3XX_CTR_DRBG_SEEDLEN];
    unsigned char *p = tmp;
    int i, j;
    int ret = 0;
    psa_status_t status;
    size_t olen;

    psa_key_attributes_t psa_attr = PSA_KEY_ATTRIBUTES_INIT;

    for( j = 0; j < CC3XX_CTR_DRBG_SEEDLEN; j += CC3XX_CTR_DRBG_BLOCKSIZE )
    {
        /*
         * Increase counter
         */
        for( i = CC3XX_CTR_DRBG_BLOCKSIZE; i > 0; i-- )
            if( ++ctx->counter[i - 1] != 0 )
                break;

        /*
         * Crypt counter block
         */

        status = cc3xx_cipher_update(
                                     &ctx->aes_ctx,
                                     ctx->counter, 16,
                                     p, CC3XX_CTR_DRBG_SEEDLEN, &olen);
        if(status != PSA_SUCCESS){
            goto exit;
        }

        p += CC3XX_CTR_DRBG_BLOCKSIZE;
    }

    for( i = 0; i < CC3XX_CTR_DRBG_SEEDLEN; i++ )
        tmp[i] ^= data[i];

    /*
     * Update key and counter
     */
    cc3xx_cipher_abort(&ctx->aes_ctx);

    psa_set_key_usage_flags(&psa_attr, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
    psa_set_key_lifetime(&psa_attr, PSA_KEY_LIFETIME_VOLATILE);
    psa_set_key_algorithm(&psa_attr, PSA_ALG_ECB_NO_PADDING);
    psa_set_key_type(&psa_attr, PSA_KEY_TYPE_AES);
    psa_set_key_bits(&psa_attr, 128);

    status = cc3xx_cipher_encrypt_setup(
                                        &ctx->aes_ctx,
                                        &psa_attr,
                                        tmp,
                                        CC3XX_CTR_DRBG_KEYSIZE,
                                        PSA_ALG_ECB_NO_PADDING);
    if( status != PSA_SUCCESS ){
        goto exit;
    }
    CC_PalMemCopy( ctx->counter, tmp + CC3XX_CTR_DRBG_KEYSIZE,
                                       CC3XX_CTR_DRBG_BLOCKSIZE );

exit:
    CC_PalMemSetZero( tmp, sizeof( tmp ) );
    return( ret );
}

/* CTR_DRBG_Instantiate with derivation function (SP 800-90A &sect;10.2.1.3.2)
 * mbedtls_ctr_drbg_update(ctx, additional, add_len)
 * implements
 * CTR_DRBG_Instantiate(entropy_input, nonce, personalization_string,
 *                      security_strength) -> initial_working_state
 * with inputs
 *   ctx->counter = all-bits-0
 *   ctx->aes_ctx = context from all-bits-0 key
 *   additional[:add_len] = entropy_input || nonce || personalization_string
 * and with outputs
 *   ctx = initial_working_state
 */
int cc3xx_ctr_drbg_update_ret(   cc3xx_ctr_drbg_context *ctx,
                                 const unsigned char *additional,
                                 size_t add_len )
{
    unsigned char add_input[CC3XX_CTR_DRBG_SEEDLEN];
    int ret = PSA_ERROR_CORRUPTION_DETECTED;

    if( add_len == 0 )
        return( 0 );

    ret = block_cipher_df( add_input, additional, add_len );

    if( ret != 0 )
        goto exit;
    if( ( ret = ctr_drbg_update_internal( ctx, add_input ) ) != 0 )
        goto exit;

exit:
    CC_PalMemSetZero( add_input, sizeof( add_input ) );
    return( ret );
}

/* CTR_DRBG_Reseed with derivation function (SP 800-90A &sect;10.2.1.4.2)
 * mbedtls_ctr_drbg_reseed(ctx, additional, len, nonce_len)
 * implements
 * CTR_DRBG_Reseed(working_state, entropy_input, additional_input)
 *                -> new_working_state
 * with inputs
 *   ctx contains working_state
 *   additional[:len] = additional_input
 * and entropy_input comes from calling ctx->f_entropy
 *                              for (ctx->entropy_len + nonce_len) bytes
 * and with output
 *   ctx contains new_working_state
 */
static int cc3xx_ctr_drbg_reseed_internal(   cc3xx_ctr_drbg_context *ctx,
                                             const unsigned char *additional,
                                             size_t len,
                                             size_t nonce_len )
{
    /* Nordic added: seed changed to static to reduce stack usage */
    static unsigned char seed[CC3XX_CTR_DRBG_MAX_SEED_INPUT];
    size_t seedlen = 0;
    int ret;

    if( ctx->entropy_len > CC3XX_CTR_DRBG_MAX_SEED_INPUT )
        return( PSA_ERROR_DATA_INVALID );
    if( nonce_len > CC3XX_CTR_DRBG_MAX_SEED_INPUT - ctx->entropy_len )
        return( PSA_ERROR_DATA_INVALID );
    if( len > CC3XX_CTR_DRBG_MAX_SEED_INPUT - ctx->entropy_len - nonce_len )
        return( PSA_ERROR_DATA_INVALID );

    CC_PalMemSetZero( seed, CC3XX_CTR_DRBG_MAX_SEED_INPUT );

    /* Gather entropy_len bytes of entropy to seed state. */
    if( 0 != ctx->f_entropy( ctx->p_entropy, seed, ctx->entropy_len ) )
    {
        return( PSA_ERROR_HARDWARE_FAILURE );
    }
    seedlen += ctx->entropy_len;

    /* Gather entropy for a nonce if requested. */
    if( nonce_len != 0 )
    {
        if( 0 != ctx->f_entropy( ctx->p_entropy, seed, nonce_len ) )
        {
            return( PSA_ERROR_HARDWARE_FAILURE );
        }
        seedlen += nonce_len;
    }

    /* Add additional data if provided. */
    if( additional != NULL && len != 0 )
    {
        CC_PalMemCopy( seed + seedlen, additional, len );
        seedlen += len;
    }

    /* Reduce to 384 bits. */
    if( ( ret = block_cipher_df( seed, seed, seedlen ) ) != 0 )
        goto exit;

    /* Update state. */
    if( ( ret = ctr_drbg_update_internal( ctx, seed ) ) != 0 )
        goto exit;
    ctx->reseed_counter = 1;

exit:
    CC_PalMemSetZero( seed, sizeof( seed ) );
    return( ret );
}

int cc3xx_ctr_drbg_reseed(   cc3xx_ctr_drbg_context *ctx,
                             const unsigned char *additional, size_t len )
{
    int ret;

    ret =  cc3xx_ctr_drbg_reseed_internal( ctx, additional, len, 0 );

    return ret;
}

/* Return a "good" nonce length for CTR_DRBG. The chosen nonce length
 * is sufficient to achieve the maximum security strength given the key
 * size and entropy length. If there is enough entropy in the initial
 * call to the entropy function to serve as both the entropy input and
 * the nonce, don't make a second call to get a nonce. */
static size_t good_nonce_len( size_t entropy_len )
{
    if( entropy_len >= CC3XX_CTR_DRBG_KEYSIZE * 3 / 2 )
        return( 0 );
    else
        return( ( entropy_len + 1 ) / 2 );
}

/* CTR_DRBG_Instantiate with derivation function (SP 800-90A &sect;10.2.1.3.2)
 * mbedtls_ctr_drbg_seed(ctx, f_entropy, p_entropy, custom, len)
 * implements
 * CTR_DRBG_Instantiate(entropy_input, nonce, personalization_string,
 *                      security_strength) -> initial_working_state
 * with inputs
 *   custom[:len] = nonce || personalization_string
 * where entropy_input comes from f_entropy for ctx->entropy_len bytes
 * and with outputs
 *   ctx = initial_working_state
 */
int cc3xx_ctr_drbg_seed(   cc3xx_ctr_drbg_context *ctx,
                           int (*f_entropy)(void *, unsigned char *, size_t),
                           void *p_entropy,
                           const unsigned char *custom,
                           size_t len )
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    int mutex_ret;
    unsigned char key[CC3XX_CTR_DRBG_KEYSIZE];
    size_t nonce_len;
    psa_status_t status;

    psa_key_attributes_t psa_attr = PSA_KEY_ATTRIBUTES_INIT;

    psa_set_key_usage_flags(&psa_attr, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
    psa_set_key_lifetime(&psa_attr, PSA_KEY_LIFETIME_VOLATILE);
    psa_set_key_algorithm(&psa_attr, PSA_ALG_ECB_NO_PADDING);
    psa_set_key_type(&psa_attr, PSA_KEY_TYPE_AES);
    psa_set_key_bits(&psa_attr, 128);

    CC_PalMemSetZero( key, CC3XX_CTR_DRBG_KEYSIZE );

    /* Initialize with an empty key. */
    status = cc3xx_cipher_encrypt_setup(
                                        &ctx->aes_ctx,
                                        &psa_attr,
                                        key,
                                        CC3XX_CTR_DRBG_KEYSIZE,
                                        PSA_ALG_ECB_NO_PADDING);
    if( status != PSA_SUCCESS ){
        return(-1);
    }



    ctx->f_entropy = f_entropy;
    ctx->p_entropy = p_entropy;

    if( ctx->entropy_len == 0 )
        ctx->entropy_len = CC3XX_CTR_DRBG_ENTROPY_LEN;
    /* ctx->reseed_counter contains the desired amount of entropy to
     * grab for a nonce (see mbedtls_ctr_drbg_set_nonce_len()).
     * If it's -1, indicating that the entropy nonce length was not set
     * explicitly, use a sufficiently large nonce for security. */
    nonce_len = ( ctx->reseed_counter >= 0 ?
                  (size_t) ctx->reseed_counter :
                  good_nonce_len( ctx->entropy_len ) );

    ctx->reseed_interval = CC3XX_CTR_DRBG_RESEED_INTERVAL;

    /* Do the initial seeding. */
    ret = cc3xx_ctr_drbg_reseed_internal( ctx, custom, len,
                                                  nonce_len );

    return( ret );
}

/* CTR_DRBG_Generate with derivation function (SP 800-90A &sect;10.2.1.5.2)
 * mbedtls_ctr_drbg_random_with_add(ctx, output, output_len, additional, add_len)
 * implements
 * CTR_DRBG_Reseed(working_state, entropy_input, additional[:add_len])
 *                -> working_state_after_reseed
 *                if required, then
 * CTR_DRBG_Generate(working_state_after_reseed,
 *                   requested_number_of_bits, additional_input)
 *                -> status, returned_bits, new_working_state
 * with inputs
 *   ctx contains working_state
 *   requested_number_of_bits = 8 * output_len
 *   additional[:add_len] = additional_input
 * and entropy_input comes from calling ctx->f_entropy
 * and with outputs
 *   status = SUCCESS (this function does the reseed internally)
 *   returned_bits = output[:output_len]
 *   ctx contains new_working_state
 */
int cc3xx_ctr_drbg_random_with_add( void *p_rng,
                              unsigned char *output, size_t output_len,
                              const unsigned char *additional, size_t add_len )
{
    int ret = 0;
    int mutex_ret;
    cc3xx_ctr_drbg_context *ctx = (cc3xx_ctr_drbg_context *) p_rng;
    unsigned char add_input[CC3XX_CTR_DRBG_SEEDLEN];
    unsigned char *p = output;
    unsigned char tmp[CC3XX_CTR_DRBG_BLOCKSIZE];
    int i;
    size_t use_len;
    size_t olen;
    psa_status_t status;

    if( output_len > CC3XX_CTR_DRBG_MAX_REQUEST )
        return( PSA_ERROR_INVALID_ARGUMENT );

    if( add_len > CC3XX_CTR_DRBG_MAX_INPUT )
        return( PSA_ERROR_INVALID_ARGUMENT );

    CC_PalMemSetZero( add_input, CC3XX_CTR_DRBG_SEEDLEN );

    if( ctx->reseed_counter > ctx->reseed_interval ||
        ctx->prediction_resistance )
    {
        if( ( ret = cc3xx_ctr_drbg_reseed( ctx, additional, add_len ) ) != 0 )
        {
            return( ret );
        }
        add_len = 0;
    }

    if( add_len > 0 )
    {

        ret = block_cipher_df( add_input, additional, add_len );

        if( ret != 0 )
            goto exit;
        if( ( ret = ctr_drbg_update_internal( ctx, add_input ) ) != 0 )
            goto exit;
    }

    while( output_len > 0 )
    {
        /*
         * Increase counter
         */
        for( i = CC3XX_CTR_DRBG_BLOCKSIZE; i > 0; i-- )
            if( ++ctx->counter[i - 1] != 0 )
                break;

        /*
         * Crypt counter block
         */
        status = cc3xx_cipher_update(
                                     &ctx->aes_ctx,
                                     ctx->counter, 16,
                                     tmp, CC3XX_CTR_DRBG_BLOCKSIZE, &olen);
        if(status != PSA_SUCCESS){
            goto exit;
        }

        use_len = ( output_len > CC3XX_CTR_DRBG_BLOCKSIZE )
            ? CC3XX_CTR_DRBG_BLOCKSIZE : output_len;
        /*
         * Copy random block to destination
         */
        CC_PalMemCopy( p, tmp, use_len );
        p += use_len;
        output_len -= use_len;
    }

    if( ( ret = ctr_drbg_update_internal( ctx, add_input ) ) != 0 )
        goto exit;

    ctx->reseed_counter++;

exit:
    CC_PalMemSetZero( add_input, sizeof( add_input ) );
    CC_PalMemSetZero( tmp, sizeof( tmp ) );
    return( ret );
}

int cc3xx_ctr_drbg_random( void *p_rng, unsigned char *output,
                             size_t output_len )
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    cc3xx_ctr_drbg_context *ctx = (cc3xx_ctr_drbg_context *) p_rng;

    ret = cc3xx_ctr_drbg_random_with_add( ctx, output, output_len, NULL, 0 );

    return( ret );
}
