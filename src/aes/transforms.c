
#include "aes/transforms.h"
#include "aes/sbox.h"

/* Thay the tung byte */
void aes_sub_bytes(aes_state_t *state)
{
    int i, j;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            state->data[i][j] = aes_sbox(state->data[i][j]);
        }
    }
}

/* Dich vong trai cac hang */
void aes_shift_rows(aes_state_t *state)
{
    int i, j;
    gf256_t temp[4];

    for (i = 1; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            temp[j] = state->data[i][(j + i) % 4];
        }

        for (j = 0; j < 4; j++)
        {
            state->data[i][j] = temp[j];
        }
    }
}

/* Tron du lieu theo tung cot */
void aes_mix_columns(aes_state_t *state)
{
    int j;
    gf256_t a, b, c, d;

    for (j = 0; j < 4; j++)
    {
        a = state->data[0][j];
        b = state->data[1][j];
        c = state->data[2][j];
        d = state->data[3][j];

        state->data[0][j] = gf256_mul(a, 2) ^
                            gf256_mul(b, 3) ^ c ^ d;

        state->data[1][j] = a ^ gf256_mul(b, 2) ^
                            gf256_mul(c, 3) ^ d;

        state->data[2][j] = a ^ b ^ gf256_mul(c, 2) ^
                            gf256_mul(d, 3);

        state->data[3][j] = gf256_mul(a, 3) ^ b ^ c ^
                            gf256_mul(d, 2);
    }
}

/* XOR State voi khoa vong */
void aes_add_round_key(aes_state_t *state,
                       const aes_state_t *round_key)
{
    int i, j;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            state->data[i][j] ^= round_key->data[i][j];
        }
    }
}

/* Thay the byte nguoc */
void aes_inv_sub_bytes(aes_state_t *state)
{
    int i, j;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            state->data[i][j] = aes_inv_sbox(state->data[i][j]);
        }
    }
}

/* Dich vong phai cac hang */
void aes_inv_shift_rows(aes_state_t *state)
{
    int i, j;
    gf256_t temp[4];

    for (i = 1; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            temp[j] = state->data[i][(j + 4 - i) % 4];
        }

        for (j = 0; j < 4; j++)
        {
            state->data[i][j] = temp[j];
        }
    }
}

/* Tron cot nguoc */
void aes_inv_mix_columns(aes_state_t *state)
{
    int j;
    gf256_t a, b, c, d;

    for (j = 0; j < 4; j++)
    {
        a = state->data[0][j];
        b = state->data[1][j];
        c = state->data[2][j];
        d = state->data[3][j];

        state->data[0][j] = gf256_mul(a, 14) ^
                            gf256_mul(b, 11) ^
                            gf256_mul(c, 13) ^
                            gf256_mul(d, 9);

        state->data[1][j] = gf256_mul(a, 9) ^
                            gf256_mul(b, 14) ^
                            gf256_mul(c, 11) ^
                            gf256_mul(d, 13);

        state->data[2][j] = gf256_mul(a, 13) ^
                            gf256_mul(b, 9) ^
                            gf256_mul(c, 14) ^
                            gf256_mul(d, 11);

        state->data[3][j] = gf256_mul(a, 11) ^
                            gf256_mul(b, 13) ^
                            gf256_mul(c, 9) ^
                            gf256_mul(d, 14);
    }
}
