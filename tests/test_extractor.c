
#include <stdio.h>
#include "lex/extractor.h"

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

/* So sanh hai mang byte */
static int bytes_equal(const gf256_t *a,
                       const gf256_t *b,
                       unsigned int n)
{
    unsigned int i;

    for (i = 0; i < n; i++)
    {
        if (a[i] != b[i])
        {
            return 0;
        }
    }

    return 1;
}

/* So sanh mang vi tri */
static int positions_equal(const unsigned int *a,
                           const unsigned int *b)
{
    unsigned int i;

    for (i = 0; i < LEX_LEAK_SIZE; i++)
    {
        if (a[i] != b[i])
        {
            return 0;
        }
    }

    return 1;
}

int main(void)
{
    aes_state_t state;
    gf256_t input[AES_BLOCK_SIZE];
    gf256_t leak[LEX_LEAK_SIZE];
    unsigned int rows[LEX_LEAK_SIZE];
    unsigned int cols[LEX_LEAK_SIZE];
    unsigned int i;
    int ok;

    const unsigned int odd_rows[LEX_LEAK_SIZE] = {0, 2, 0, 2};
    const unsigned int odd_cols[LEX_LEAK_SIZE] = {0, 0, 2, 2};
    const unsigned int even_rows[LEX_LEAK_SIZE] = {0, 2, 0, 2};
    const unsigned int even_cols[LEX_LEAK_SIZE] = {1, 1, 3, 3};

    /* FIPS-197 C.1: State sau vong 1 va sau vong 2 */
    const gf256_t round1_out[AES_BLOCK_SIZE] =
    {
        0x89, 0xD8, 0x10, 0xE8, 0x85, 0x5A, 0xCE, 0x68,
        0x2D, 0x18, 0x43, 0xD8, 0xCB, 0x12, 0x8F, 0xE4
    };

    const gf256_t round2_out[AES_BLOCK_SIZE] =
    {
        0x49, 0x15, 0x59, 0x8F, 0x55, 0xE5, 0xD7, 0xA0,
        0xDA, 0xCA, 0x94, 0xFA, 0x1F, 0x0A, 0x63, 0xF7
    };

    const gf256_t expected_round1[LEX_LEAK_SIZE] = {0x89, 0x10, 0x2D, 0x43};
    const gf256_t expected_round2[LEX_LEAK_SIZE] = {0x55, 0xD7, 0x1F, 0x63};

    /* Byte thu k co gia tri k: de nhin ra chi so */
    const gf256_t expected_odd[LEX_LEAK_SIZE] = {0, 2, 8, 10};
    const gf256_t expected_even[LEX_LEAK_SIZE] = {4, 6, 12, 14};

    printf("===== LEX EXTRACTOR UNIT TEST =====\n\n");

    /* TC01: Vi tri leak vong le */
    lex_leak_positions(1, rows, cols);
    check("TC01 - Odd round positions",
          positions_equal(rows, odd_rows) &&
          positions_equal(cols, odd_cols));

    /* TC02: Vi tri leak vong chan */
    lex_leak_positions(2, rows, cols);
    check("TC02 - Even round positions",
          positions_equal(rows, even_rows) &&
          positions_equal(cols, even_cols));

    /* TC03: Vong le / chan xen ke tu vong 1 den vong 20 */
    ok = 1;

    for (i = 1; i <= 20; i++)
    {
        lex_leak_positions(i, rows, cols);

        if (i % 2 == 1)
        {
            ok = ok && positions_equal(cols, odd_cols);
        }
        else
        {
            ok = ok && positions_equal(cols, even_cols);
        }
    }

    check("TC03 - Odd/even rounds alternate", ok);

    /* TC04, TC05: Trich leak tren State 00..0F */
    for (i = 0; i < AES_BLOCK_SIZE; i++)
    {
        input[i] = (gf256_t)i;
    }

    state_load(&state, input);

    lex_extract_leak(&state, 1, leak);
    check("TC04 - Odd leak = bytes 0, 2, 8, 10",
          bytes_equal(leak, expected_odd, LEX_LEAK_SIZE));

    lex_extract_leak(&state, 2, leak);
    check("TC05 - Even leak = bytes 4, 6, 12, 14",
          bytes_equal(leak, expected_even, LEX_LEAK_SIZE));

    /* TC06, TC07: Trich leak tren State that cua FIPS-197 */
    state_load(&state, round1_out);
    lex_extract_leak(&state, 1, leak);
    check("TC06 - FIPS-197 round 1 leak = 89 10 2D 43",
          bytes_equal(leak, expected_round1, LEX_LEAK_SIZE));

    state_load(&state, round2_out);
    lex_extract_leak(&state, 2, leak);
    check("TC07 - FIPS-197 round 2 leak = 55 D7 1F 63",
          bytes_equal(leak, expected_round2, LEX_LEAK_SIZE));

    /* TC08: Tham so khong hop le */
    check("TC08 - Invalid arguments rejected",
          lex_leak_positions(0, rows, cols) == -1 &&
          lex_leak_positions(1, NULL, cols) == -1 &&
          lex_extract_leak(NULL, 1, leak) == -1 &&
          lex_extract_leak(&state, 0, leak) == -1 &&
          lex_extract_leak(&state, 1, NULL) == -1);

    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %u\n", passed + failed);
    printf("Passed: %u\n", passed);
    printf("Failed: %u\n", failed);

    return failed == 0 ? 0 : 1;
}
