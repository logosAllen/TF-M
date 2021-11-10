#include "tfm_internal_trusted_storage.h"

#include "tfm_hal_its.h"
#include "tfm_hal_ps.h"
#include "flash/its_flash.h"
#include "flash_fs/its_flash_fs.h"
#include "psa_manifest/pid.h"
#include "tfm_memory_utils.h"
#include "tfm_its_defs.h"
#include "tfm_its_req_mngr.h"
#include "its_utils.h"
#include "tfm_sp_log.h"

#ifdef TFM_ITS_ENCRYPT

/* Global encryption counter which resets per boot. The counter ensures that the nonce will not be
 * identical for consecutive file writes in the same session.
 */
static uint32_t g_enc_counter;

/* The global nonce seed which is fetched once in every boot. The seed is used
 * as part of the nonce and allows the platforms to diversify their nonces across resets. Note
 * that the way that this seed is generated is platform specific, so the diversification is
 * optional.
 */
static uint8_t g_enc_nonce_seed[TFM_ITS_ENC_NONCE_LENGTH - sizeof(g_enc_counter)];

/**
 * \brief Fills the AEAD additional data used for the encryption/decryption
 *
 * \details The additional data are not encypted their integrity is checked. For the ITS encryption
 *          we use the file id, the file flags and the data size of the file as addditional data.
 *
 * \param[out]  add       Additional data
 * \param[in]   add_size  Additional data size in bytes
 * \param[in]   fid       Identifier of the file
 * \param[in]   fid_size  Identifier of the file size in bytes
 * \param[in]   flags     Flags of the file
 * \param[in]   data_size Data size in bytes
 *
 * \retval PSA_SUCCESS                On success
 * \retval PSA_ERROR_INVALID_ARGUMENT When the addditional data buffer is not the correct size
 *
 */
static psa_status_t tfm_its_fill_enc_add(uint8_t *add,
                                         size_t add_size,
                                         uint8_t *fid,
                                         size_t fid_size,
                                         uint32_t flags,
                                         size_t data_size)

{
    /* Only the user flags are populated in the function which
     * gets the file info from ITS (see its_flash_fs_file_get_info).
     * We use the same flags for comformity.
     */
    uint32_t user_flags = flags & ITS_FLASH_FS_USER_FLAGS_MASK;

    /* The additional data consist of the file id, the flags and the data size of the file */
    if (add_size != (ITS_FILE_ID_SIZE + sizeof(user_flags) + sizeof(data_size))) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    tfm_memcpy(add, fid, fid_size);
    tfm_memcpy(add + fid_size, &user_flags, sizeof(user_flags));
    tfm_memcpy(add + fid_size + sizeof(user_flags), &data_size, sizeof(data_size));

    return PSA_SUCCESS;
}

/**
 * \brief Fills the AEAD nonce used for the encryption/decryption
 *
 * \details The nonce is filled with a platform specific seed and a global counter to allow
 *          differenciation between different files.
 *
 * \param[out]  nonce            Nonce
 * \param[in]   nonce_size       Nonce size in bytes
 *
 * \retval PSA_SUCCESS                On success
 * \retval PSA_ERROR_INVALID_ARGUMENT When the nonce buffer is not the correct size
 *
 */
static psa_status_t tfm_its_fill_enc_nonce(uint8_t *nonce,
                                           size_t nonce_size)
{
    if( nonce_size != sizeof(g_enc_nonce_seed) + sizeof(g_enc_counter)){
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    tfm_memcpy(nonce, g_enc_nonce_seed, sizeof(g_enc_nonce_seed));
    tfm_memcpy(nonce + sizeof(g_enc_nonce_seed), &g_enc_counter, sizeof(g_enc_counter));

    return PSA_SUCCESS;
}

psa_status_t tfm_its_crypt_file(struct its_flash_fs_file_info_t *finfo,
                                uint8_t *fid,
                                size_t fid_size,
                                uint8_t *input,
                                size_t input_size,
                                uint8_t *output,
                                size_t output_size,
                                bool is_encrypt)
{

    struct tfm_hal_its_aead_ctx aead_ctx = {0};
    size_t output_length = 0;
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;


	/* Get the nonce seed the first time that we call the crypto function */
	if (g_enc_counter == 0) {
        status = tfm_hal_its_aead_get_nonce_seed(g_enc_nonce_seed, sizeof(g_enc_nonce_seed));

		if (status != PSA_SUCCESS) {
			return status;
		}
	}

	status =  tfm_its_fill_enc_add(finfo->add,
                                   sizeof(finfo->add),
                                   fid,
                                   fid_size,
                                   finfo->flags,
                                   finfo->size_max);
    if (status != PSA_SUCCESS) {
        return status;
    }

	/* When we decrypt the nonce is already populated, when we encrypt we need to populate it */
	if(is_encrypt){
		status = tfm_its_fill_enc_nonce(finfo->nonce,
										sizeof(finfo->nonce));

		if (status != PSA_SUCCESS) {
			return status;
		}

		g_enc_counter++;
	}

    status = tfm_hal_its_aead_set_deriv_label(&aead_ctx,
                                              fid,
                                              fid_size);
    if (status != PSA_SUCCESS) {
        return status;
    }

    status = tfm_hal_its_aead_set_nonce(&aead_ctx,
                                        finfo->nonce,
                                        sizeof(finfo->nonce));
    if (status != PSA_SUCCESS) {
        return status;
    }

    status = tfm_hal_its_aead_set_add(&aead_ctx,
                                      finfo->add,
                                      sizeof(finfo->add));
    if (status != PSA_SUCCESS) {
        return status;
    }

    status = tfm_hal_its_aead_set_tag(&aead_ctx,
                                      finfo->tag,
                                      sizeof(finfo->tag));
    if (status != PSA_SUCCESS) {
        return status;
    }

    if (is_encrypt) {
        status = tfm_hal_its_aead_encrypt(&aead_ctx,
                                          input,
                                          input_size,
                                          output,
                                          output_size,
                                          &output_length);
    } else {
        status = tfm_hal_its_aead_decrypt(&aead_ctx,
                                          input,
                                          input_size,
                                          output,
                                          output_size,
                                          &output_length);
    }

    if (status != PSA_SUCCESS) {
        return status;
    }

	/* Only when encrypting  */
    if (is_encrypt) {
		finfo->plaintext_size = finfo->size_max;
		finfo->size_max = output_length;
	}

    return PSA_SUCCESS;
}
#endif