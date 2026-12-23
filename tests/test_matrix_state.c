
#include <stdio.h>
#include "core/matrix_state.h"

static unsigned int passed = 0;
static unsigned int failed = 0;

/* Kiem tra ket qua test case */
static void check(const char *name, int condition)
{
    if (condition)
    {
        printf("[PASS] %s\n", name);
        passed++;
    }
    else
    {
        printf("[FAIL] %s\n", name);
        failed++;
    }
}

/* So sanh hai ma tran State */
static int state_equal(const aes_state_t *a,
                       const aes_state_t *b)
{
    unsigned int r, c;

    for (r = 0; r < AES_STATE_ROWS; r++)
    {
        for (c = 0; c < AES_STATE_COLS; c++)
        {
            if (a->data[r][c] != b->data[r][c])
            {
                return 0;
            }
        }
    }

    return 1;
}

int main(void)
{
    aes_state_t state;
    aes_state_t copied;
    aes_state_t cleared;

    const gf256_t input[AES_BLOCK_SIZE] =
    {
        0x00, 0x11, 0x22, 0x33,
        0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xAA, 0xBB,
        0xCC, 0xDD, 0xEE, 0xFF
    };

    const aes_state_t expected =
    {
        {
            {0x00, 0x44, 0x88, 0xCC},
            {0x11, 0x55, 0x99, 0xDD},
            {0x22, 0x66, 0xAA, 0xEE},
            {0x33, 0x77, 0xBB, 0xFF}
        }
    };

    const aes_state_t zero = {0};

    gf256_t output[AES_BLOCK_SIZE];

    unsigned int i;
    int equal = 1;

    printf("===== MATRIX STATE UNIT TEST =====\n\n");

    /* TC01: Load input into State */
    state_load(&state, input);

    check("TC01 - State load",
          state_equal(&state, &expected));

    /* TC02: Store State into output */
    state_store(&expected, output);

    for (i = 0; i < AES_BLOCK_SIZE; i++)
    {
        if (output[i] != input[i])
        {
            equal = 0;
            break;
        }
    }

    check("TC02 - State store", equal);

    /* TC03: Copy State */
    state_copy(&copied, &state);

    check("TC03 - State copy",
          state_equal(&copied, &expected));

    /* TC04: Copy independence */
    copied.data[0][0] = 0xFF;

    check("TC04 - Copy independence",
          state_equal(&state, &expected));

    /* TC05: Clear State */
    state_copy(&cleared, &expected);
    state_clear(&cleared);

    check("TC05 - State clear",
          state_equal(&cleared, &zero));

    /* TC06: Load and store round trip */
    state_load(&state, input);
    state_store(&state, output);

    equal = 1;

    for (i = 0; i < AES_BLOCK_SIZE; i++)
    {
        if (output[i] != input[i])
        {
            equal = 0;
            break;
        }
    }

    check("TC06 - Load and store round trip", equal);

    /* Display State */
    printf("\n===== STATE MATRIX =====\n");
    state_print(&state);

    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %u\n", passed + failed);
    printf("Passed: %u\n", passed);
    printf("Failed: %u\n", failed);

    return failed == 0 ? 0 : 1;
}
