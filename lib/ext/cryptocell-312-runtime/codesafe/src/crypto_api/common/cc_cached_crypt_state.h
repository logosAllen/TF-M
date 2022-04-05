#include "psa/crypto.h"
#include <stdlib.h>
#include <stdbool.h>

typedef enum {
  FILL_UNPROCESSED_DATA,
  PROCESS_UNPROCESSED_DATA,
  PROCESS_FULL_BLOCKS,
  NO_ACTION
} CachedCryptStateAction_t;

typedef struct {
  size_t input_remaining_bytes;
  size_t input_consumed_bytes;
  size_t output_consumed_bytes;
  size_t unprocessed_consumed_bytes;
  size_t block_size;
  size_t next_action_input_bytes;
  size_t next_action_output_bytes;
  bool always_cache_last_block;
  CachedCryptStateAction_t next_action;
} CachedCryptState_t;

psa_status_t init_cached_crypt_state(CachedCryptState_t *state,
                                     size_t unprocessed_data_used,
                                     size_t unprocessed_data_size,
                                     size_t input_size, size_t block_size,
                                     bool always_cache_last_block);

void get_next_cached_crypt_state(CachedCryptState_t *state);
