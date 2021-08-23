#include "mbedtls/ctr_drbg.h"
#include "mbedtls/hmac_drbg.h"
#include "mbedtls/entropy.h"
#include "psa/crypto.h"
#include "cc_rnd_common.h"


#define CC3XX_CTR_DRBG_INITIALIZED 0x5A44A5A8
#define CC3XX_HMAC_DRBG_INITIALIZED 0xA533A5A9


psa_status_t cc3xx_ctr_drbg_get_ctx(CCRndContext_t *rnd_ctx);
