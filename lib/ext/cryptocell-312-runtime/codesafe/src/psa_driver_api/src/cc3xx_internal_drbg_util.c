#include "cc3xx_internal_drbg_util.h"
#include "cc3xx_psa_ctr_drbg.h"
#include "cc3xx_psa_entropy.h"
#include "psa/crypto.h"
#include "cc_rnd_common.h"
#include "cc_pal_mem.h"

#include "mbedtls/ctr_drbg.h"
#include "mbedtls/hmac_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/entropy_poll.h"

mbedtls_ctr_drbg_context global_ctr_drbg_ctx;
mbedtls_entropy_context global_entropy_ctx;

size_t cc3xx_ctr_drbg_initialized;
size_t cc3xx_hmac_drbg_initialized;

psa_status_t cc3xx_ctr_drbg_get_ctx(CCRndContext_t *rnd_ctx){

	int error;

	if(cc3xx_ctr_drbg_initialized != CC3XX_CTR_DRBG_INITIALIZED){
		CC_PalMemSetZero(&global_ctr_drbg_ctx, sizeof(mbedtls_ctr_drbg_context));
		CC_PalMemSetZero(&global_entropy_ctx, sizeof(mbedtls_entropy_context));

		mbedtls_ctr_drbg_init( &global_ctr_drbg_ctx );
		mbedtls_entropy_init( &global_entropy_ctx );

		error = mbedtls_ctr_drbg_seed(&global_ctr_drbg_ctx , mbedtls_entropy_func, &global_entropy_ctx, NULL, 0);
		if (error != 0) {
			return PSA_ERROR_GENERIC_ERROR;
		}

		cc3xx_ctr_drbg_initialized = CC3XX_CTR_DRBG_INITIALIZED;
	}


	rnd_ctx->rndState = &global_ctr_drbg_ctx;
	rnd_ctx->entropyCtx = &global_entropy_ctx;

	error = CC_RndSetGenerateVectorFunc(rnd_ctx, mbedtls_ctr_drbg_random);
	if (error != 0) {
		cc3xx_ctr_drbg_initialized = 0;
		return PSA_ERROR_GENERIC_ERROR;
	}

	return PSA_SUCCESS;
}
