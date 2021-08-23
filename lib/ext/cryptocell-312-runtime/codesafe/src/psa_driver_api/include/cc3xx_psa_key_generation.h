#include "psa/crypto.h"

psa_status_t cc3xx_psa_generate_key(const psa_key_attributes_t *attributes, uint8_t *key_buffer,
				    size_t key_buffer_size, size_t *key_buffer_length);

psa_status_t cc3xx_psa_export_public_key(const psa_key_attributes_t *attributes,
					 const uint8_t *key_buffer, size_t key_buffer_size,
					 uint8_t *data, size_t data_size, size_t *data_length);

psa_status_t cc3xx_psa_import_key(const psa_key_attributes_t *attributes, const uint8_t *key_buffer,
				  size_t key_buffer_size, uint8_t *data, size_t data_size,
				  size_t *data_length);
