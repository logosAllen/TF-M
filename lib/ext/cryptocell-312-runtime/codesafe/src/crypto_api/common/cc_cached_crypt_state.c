#include "cc_cached_crypt_state.h"
#include "cc_pal_mem.h"
#include "psa/crypto.h"

void get_next_cached_crypt_state(CachedCryptState_t *state) {
  if (state == NULL) {
    return;
  }

  size_t unprocessed_remaining_bytes =
      state->block_size - state->unprocessed_consumed_bytes;
  size_t blocks_todo = 0;

  state->input_consumed_bytes += state->next_action_input_bytes;
  state->output_consumed_bytes += state->next_action_output_bytes;

  /* If the unprocessed dasta are filled we need to either process them or do
   * nothing if we always cache the last block */
  if (state->unprocessed_consumed_bytes == state->block_size) {
    if (state->always_cache_last_block && state->input_remaining_bytes == 0) {
      state->next_action = NO_ACTION;
      state->next_action_input_bytes = 0;
      state->next_action_output_bytes = 0;
    } else {
      state->next_action = PROCESS_UNPROCESSED_DATA;
      state->next_action_input_bytes = 0;
      state->next_action_output_bytes = state->block_size;
      state->unprocessed_consumed_bytes = 0;
    }
    return;
  };

  if (state->input_remaining_bytes <= 0) {
    state->next_action = NO_ACTION;
    return;
  }


  /* Fill the unprocessed data if needed */
  if (unprocessed_remaining_bytes > state->input_remaining_bytes ||
      state->unprocessed_consumed_bytes != 0) {
    state->next_action = FILL_UNPROCESSED_DATA;

    if (unprocessed_remaining_bytes > state->input_remaining_bytes) {
      state->next_action_input_bytes = state->input_remaining_bytes;
    } else {
      state->next_action_input_bytes = unprocessed_remaining_bytes;
    }

    state->unprocessed_consumed_bytes += state->next_action_input_bytes;
    state->input_remaining_bytes -= state->next_action_input_bytes;
    state->next_action_output_bytes = 0;
    return;
  } else if (unprocessed_remaining_bytes == state->input_remaining_bytes) {
    if (state->always_cache_last_block) {
      state->next_action = FILL_UNPROCESSED_DATA;
      state->next_action_input_bytes = state->input_remaining_bytes;
      state->unprocessed_consumed_bytes += state->next_action_input_bytes;
      state->input_remaining_bytes -= state->next_action_input_bytes;
      state->next_action_output_bytes = 0;
      return;
    }
  }

  blocks_todo = state->input_remaining_bytes / state->block_size;

  /* Process full blocks, as expected by CryptoCell */
  if (blocks_todo > 0) {
    state->next_action = PROCESS_FULL_BLOCKS;
    state->next_action_input_bytes = blocks_todo * state->block_size;

    if (state->always_cache_last_block &&
        state->next_action_input_bytes == state->input_remaining_bytes) {
      state->next_action_input_bytes -= state->block_size;
    }

    state->next_action_output_bytes = state->next_action_input_bytes;
    state->input_remaining_bytes -= state->next_action_input_bytes;
    return;
  }

  /* We should never reach here */
  state->next_action = NO_ACTION;
  return;
}

psa_status_t init_cached_crypt_state(CachedCryptState_t *state,
                                     size_t unprocessed_data_used,
                                     size_t unprocessed_data_size,
                                     size_t input_size, size_t block_size,
                                     bool always_cache_last_block) {
  if (state == NULL || unprocessed_data_size != block_size) {
    return PSA_ERROR_INVALID_ARGUMENT;
  }

  CC_PalMemSetZero(state, sizeof(CachedCryptState_t));
  state->input_remaining_bytes = input_size;
  state->block_size = block_size;
  state->always_cache_last_block = always_cache_last_block;
  state->unprocessed_consumed_bytes = unprocessed_data_used;

  get_next_cached_crypt_state(state);

  return PSA_SUCCESS;
}