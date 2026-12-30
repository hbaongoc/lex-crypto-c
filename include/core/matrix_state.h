
#ifndef MATRIX_STATE_H
#define MATRIX_STATE_H

#include "core/gf256.h"

#define AES_STATE_ROWS 4
#define AES_STATE_COLS 4
#define AES_BLOCK_SIZE 16

/* Cau truc ma tran State cua AES */
typedef struct
{
    gf256_t data[AES_STATE_ROWS][AES_STATE_COLS];
} aes_state_t;

/* Chuyen mang 16 byte thanh ma tran State */
void state_load(aes_state_t *state,
                const gf256_t input[AES_BLOCK_SIZE]);

/* Chuyen ma tran State thanh mang 16 byte */
void state_store(const aes_state_t *state,
                 gf256_t output[AES_BLOCK_SIZE]);

/* Sao chep ma tran State */
void state_copy(aes_state_t *dest,
                const aes_state_t *src);

/* Dua tat ca phan tu ve 0 */
void state_clear(aes_state_t *state);

/* In ma tran State */
void state_print(const aes_state_t *state);

#endif
