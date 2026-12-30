
#include <stdio.h>
#include "core/matrix_state.h"

/* Nap 16 byte vao ma tran State theo cot */
void state_load(aes_state_t *state,
                const gf256_t input[AES_BLOCK_SIZE])
{
    unsigned int r, c;

    for (c = 0; c < AES_STATE_COLS; c++)
    {
        for (r = 0; r < AES_STATE_ROWS; r++)
        {
            state->data[r][c] = input[4 * c + r];
        }
    }
}

/* Chuyen ma tran State ve mang 16 byte */
void state_store(const aes_state_t *state,
                 gf256_t output[AES_BLOCK_SIZE])
{
    unsigned int r, c;

    for (c = 0; c < AES_STATE_COLS; c++)
    {
        for (r = 0; r < AES_STATE_ROWS; r++)
        {
            output[4 * c + r] = state->data[r][c];
        }
    }
}

/* Sao chep ma tran State */
void state_copy(aes_state_t *dest,
                const aes_state_t *src)
{
    unsigned int r, c;

    for (r = 0; r < AES_STATE_ROWS; r++)
    {
        for (c = 0; c < AES_STATE_COLS; c++)
        {
            dest->data[r][c] = src->data[r][c];
        }
    }
}

/* Dua cac phan tu cua State ve 0 */
void state_clear(aes_state_t *state)
{
    unsigned int r, c;

    for (r = 0; r < AES_STATE_ROWS; r++)
    {
        for (c = 0; c < AES_STATE_COLS; c++)
        {
            state->data[r][c] = 0;
        }
    }
}

/* Hien thi ma tran State duoi dang hexadecimal */
void state_print(const aes_state_t *state)
{
    unsigned int r, c;

    for (r = 0; r < AES_STATE_ROWS; r++)
    {
        for (c = 0; c < AES_STATE_COLS; c++)
        {
            printf("%02X ",
                   (unsigned int)state->data[r][c]);
        }

        printf("\n");
    }
}
