
#include <stdio.h>
#include "core/gf256.h"

static unsigned int passed = 0;
static unsigned int failed = 0;

/* Kiem tra ket qua cua tung test case */
static void check(const char *name,
                  gf256_t actual,
                  gf256_t expected)
{
    if (actual == expected)
    {
        printf("[PASS] %s\n", name);
        passed++;
    }
    else
    {
        printf("[FAIL] %s: expected 0x%02X, got 0x%02X\n",
               name,
               (unsigned int)expected,
               (unsigned int)actual);
        failed++;
    }
}

int main(void)
{
    unsigned int i;

    printf("===== GF256 UNIT TEST =====\n\n");

    /* TC01: Addition */
    check("TC01 - Addition",
          gf256_add(0x57, 0x83), 0xD4);

    /* TC02: Subtraction */
    check("TC02 - Subtraction",
          gf256_sub(0x57, 0x83), 0xD4);

    /* TC03: Xtime without reduction */
    check("TC03 - Xtime without reduction",
          gf256_xtime(0x57), 0xAE);

    /* TC04: Xtime with reduction */
    check("TC04 - Xtime with reduction",
          gf256_xtime(0xAE), 0x47);

    /* TC05: AES multiplication example */
    check("TC05 - Multiplication",
          gf256_mul(0x57, 0x13), 0xFE);

    /* TC06: Multiplication by zero */
    check("TC06 - Multiplication by zero",
          gf256_mul(0x57, 0x00), 0x00);

    /* TC07: Multiplication by one */
    check("TC07 - Multiplication by one",
          gf256_mul(0x57, 0x01), 0x57);

    /* TC08: Power with exponent zero */
    check("TC08 - Power zero",
          gf256_pow(0x57, 0), 0x01);

    /* TC09: Power with exponent two */
    check("TC09 - Power two",
          gf256_pow(0x02, 2), 0x04);

    /* TC10: Multiplicative inverse */
    check("TC10 - Multiplicative inverse",
          gf256_inv(0x53), 0xCA);

    /* TC11: Inverse of zero convention */
    check("TC11 - Inverse of zero",
          gf256_inv(0x00), 0x00);

    /* TC12: Verify all 255 nonzero elements */
    for (i = 1; i < 256; i++)
    {
        gf256_t a = (gf256_t)i;

        if (gf256_mul(a, gf256_inv(a)) != 0x01)
        {
            break;
        }
    }

    check("TC12 - All nonzero inverses",
          (gf256_t)(i == 256), 0x01);

    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %u\n", passed + failed);
    printf("Passed: %u\n", passed);
    printf("Failed: %u\n", failed);

    return failed == 0 ? 0 : 1;
}
