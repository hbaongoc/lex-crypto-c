#include <stdio.h>
#include "lex/iv_setup.h"

static int passed = 0;
static int failed = 0;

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

/* So sanh trang thai S voi ket qua mong doi */
static void check_state(const char *name, aes_state_t *state,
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

/* Kiem tra hai trang thai co giong nhau khong */
static int same_state(const aes_state_t *a, const aes_state_t *b)
{
    int r, c;

    for (r = 0; r < 4; r++)
    {
        for (c = 0; c < 4; c++)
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
    lex_context_t ctx;
    aes_state_t old_state;
    int i;

    /* FIPS-197, Appendix C.1 (IV dong vai tro ban ro) */
    gf256_t key_c1[16] =
    {
        0x00, 0x01, 0x02, 0x03,
        0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B,
        0x0C, 0x0D, 0x0E, 0x0F
    };

    gf256_t iv_c1[16] =
    {
        0x00, 0x11, 0x22, 0x33,
        0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xAA, 0xBB,
        0xCC, 0xDD, 0xEE, 0xFF
    };

    gf256_t s_c1[16] =
    {
        0x69, 0xC4, 0xE0, 0xD8,
        0x6A, 0x7B, 0x04, 0x30,
        0xD8, 0xCD, 0xB7, 0x80,
        0x70, 0xB4, 0xC5, 0x5A
    };

    /* FIPS-197, Appendix B */
    gf256_t key_b[16] =
    {
        0x2B, 0x7E, 0x15, 0x16,
        0x28, 0xAE, 0xD2, 0xA6,
        0xAB, 0xF7, 0x15, 0x88,
        0x09, 0xCF, 0x4F, 0x3C
    };

    gf256_t iv_b[16] =
    {
        0x32, 0x43, 0xF6, 0xA8,
        0x88, 0x5A, 0x30, 0x8D,
        0x31, 0x31, 0x98, 0xA2,
        0xE0, 0x37, 0x07, 0x34
    };

    gf256_t s_b[16] =
    {
        0x39, 0x25, 0x84, 0x1D,
        0x02, 0xDC, 0x09, 0xFB,
        0xDC, 0x11, 0x85, 0x97,
        0x19, 0x6A, 0x0B, 0x32
    };

    printf("===== IV SETUP UNIT TEST =====\n\n");

    /* S = AES_K(IV) */
    lex_context_init(&ctx);
    lex_context_set_key(&ctx, key_c1, 16);

    check("TC01 - IV setup",
          lex_iv_setup(&ctx, iv_c1, 16) == LEX_OK);

    check_state("TC02 - S = AES_K(IV) (FIPS-197 C.1)",
                &ctx.state, s_c1);

    check("TC03 - IV flag set and counters reset",
          ctx.iv_set == 1 && ctx.block_count == 0 &&
          ctx.keystream_len == 0);

    /* Doi khoa roi nap IV khac */
    lex_context_set_key(&ctx, key_b, 16);

    check("TC04 - IV setup after changing key",
          lex_iv_setup(&ctx, iv_b, 16) == LEX_OK);

    check_state("TC05 - S = AES_K(IV) (FIPS-197 Appendix B)",
                &ctx.state, s_b);

    /* IV khac thi S khac */
    old_state = ctx.state;
    lex_iv_setup(&ctx, iv_c1, 16);

    check("TC06 - Different IV gives different S",
          !same_state(&old_state, &ctx.state));

    /* Nap IV moi thi bo dem ve 0 */
    for (i = 0; i < 3; i++)
    {
        lex_context_begin_block(&ctx);
    }

    lex_iv_setup(&ctx, iv_b, 16);

    check("TC07 - New IV resets block counter",
          ctx.block_count == 0);

    /* Du lieu sai */
    check("TC08 - NULL IV",
          lex_iv_setup(&ctx, NULL, 16) == LEX_ERR_NULL_POINTER);

    check("TC09 - IV wrong length",
          lex_iv_setup(&ctx, iv_c1, 15) == LEX_ERR_IV_LENGTH);

    check("TC10 - NULL context",
          lex_iv_setup(NULL, iv_c1, 16) == LEX_ERR_NULL_POINTER);

    lex_context_init(&ctx);

    check("TC11 - IV setup without key",
          lex_iv_setup(&ctx, iv_c1, 16) == LEX_ERR_KEY_NOT_SET);

    /* Dung het 500 lan AES thi phai nap IV moi */
    lex_context_set_key(&ctx, key_c1, 16);
    lex_iv_setup(&ctx, iv_c1, 16);

    for (i = 0; i < LEX_MAX_BLOCKS_PER_IV; i++)
    {
        lex_context_begin_block(&ctx);
    }

    check("TC12 - IV used up after 500 blocks",
          lex_context_begin_block(&ctx) == LEX_ERR_IV_EXHAUSTED);

    lex_iv_setup(&ctx, iv_b, 16);

    check("TC13 - New IV can be used again",
          lex_context_begin_block(&ctx) == LEX_OK);

    lex_context_clear(&ctx);

    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %d\n", passed + failed);
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);

    return failed == 0 ? 0 : 1;
}
