
#ifndef AES_TRANSFORMS_H
#define AES_TRANSFORMS_H

#include "core/matrix_state.h"

/* Cac phep bien doi thuan */
void aes_sub_bytes(aes_state_t *state);
void aes_shift_rows(aes_state_t *state);
void aes_mix_columns(aes_state_t *state);
void aes_add_round_key(aes_state_t *state,
                       const aes_state_t *round_key);

/* Cac phep bien doi nguoc */
void aes_inv_sub_bytes(aes_state_t *state);
void aes_inv_shift_rows(aes_state_t *state);
void aes_inv_mix_columns(aes_state_t *state);

#endif
