
#include <stdio.h>
#include "aes/transforms.h"

static int passed = 0;
static int failed = 0;

static void check(const char *name, aes_state_t *state,
                  const gf256_t expected[16])
{
    gf256_t output[16];
    int i;

    state_store(state, output);

    for (i = 0; i < 16; i++)
    {
        if (output[i] != expected[i])
        {
            printf("[FAIL] %s\n", name);
            printf("Byte %d: expected %02X, got %02X\n",
                   i, (unsigned int)expected[i],
                   (unsigned int)output[i]);
            failed++;
            return;
        }
    }

    printf("[PASS] %s\n", name);
    passed++;
}

int main(void)
{
    aes_state_t state, key;

    gf256_t input[16] =
    {
        0x00, 0x10, 0x20, 0x30,
        0x40, 0x50, 0x60, 0x70,
        0x80, 0x90, 0xA0, 0xB0,
        0xC0, 0xD0, 0xE0, 0xF0
    };

    gf256_t sub[16] =
    {
        0x63, 0xCA, 0xB7, 0x04,
        0x09, 0x53, 0xD0, 0x51,
        0xCD, 0x60, 0xE0, 0xE7,
        0xBA, 0x70, 0xE1, 0x8C
    };

    gf256_t shift[16] =
    {
        0x63, 0x53, 0xE0, 0x8C,
        0x09, 0x60, 0xE1, 0x04,
        0xCD, 0x70, 0xB7, 0x51,
        0xBA, 0xCA, 0xD0, 0xE7
    };

    gf256_t mix[16] =
    {
        0x5F, 0x72, 0x64, 0x15,
        0x57, 0xF5, 0xBC, 0x92,
        0xF7, 0xBE, 0x3B, 0x29,
        0x1D, 0xB9, 0xF9, 0x1A
    };

    gf256_t round_key[16] =
    {
        0xD6, 0xAA, 0x74, 0xFD,
        0xD2, 0xAF, 0x72, 0xFA,
        0xDA, 0xA6, 0x78, 0xF1,
        0xD6, 0xAB, 0x76, 0xFE
    };

    gf256_t result[16] =
    {
        0x89, 0xD8, 0x10, 0xE8,
        0x85, 0x5A, 0xCE, 0x68,
        0x2D, 0x18, 0x43, 0xD8,
        0xCB, 0x12, 0x8F, 0xE4
    };

    printf("===== AES TRANSFORMS TEST =====\n\n");

    /* Kiem tra cac phep bien doi thuan */
    state_load(&state, input);
    aes_sub_bytes(&state);
    check("TC01 - SubBytes", &state, sub);

    state_load(&state, sub);
    aes_shift_rows(&state);
    check("TC02 - ShiftRows", &state, shift);

    state_load(&state, shift);
    aes_mix_columns(&state);
    check("TC03 - MixColumns", &state, mix);

    state_load(&state, mix);
    state_load(&key, round_key);
    aes_add_round_key(&state, &key);
    check("TC04 - AddRoundKey", &state, result);

    /* Kiem tra cac phep bien doi nguoc */
    state_load(&state, sub);
    aes_inv_sub_bytes(&state);
    check("TC05 - InvSubBytes", &state, input);

    state_load(&state, shift);
    aes_inv_shift_rows(&state);
    check("TC06 - InvShiftRows", &state, sub);

    state_load(&state, mix);
    aes_inv_mix_columns(&state);
    check("TC07 - InvMixColumns", &state, shift);

    /* XOR hai lan voi cung mot khoa */
    state_load(&state, mix);
    aes_add_round_key(&state, &key);
    aes_add_round_key(&state, &key);
    check("TC08 - AddRoundKey twice", &state, mix);

    /* Kiem tra mot vong AES */
    state_load(&state, input);
    aes_sub_bytes(&state);
    aes_shift_rows(&state);
    aes_mix_columns(&state);
    aes_add_round_key(&state, &key);

    check("TC09 - Full AES round", &state, result);

    /* Dao nguoc mot vong AES */
    aes_add_round_key(&state, &key);
    aes_inv_mix_columns(&state);
    aes_inv_shift_rows(&state);
    aes_inv_sub_bytes(&state);

    check("TC10 - Reverse AES round", &state, input);

    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %d\n", passed + failed);
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);

    return failed == 0 ? 0 : 1;
}
