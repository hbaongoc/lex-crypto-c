#include <stdio.h>
#include "lex/context.h"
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

/* So sanh mot khoa vong (16 byte) voi ket qua mong doi */
static int same_bytes(const gf256_t *round_key,
                      const gf256_t expected[16])
{
    int i;

    for (i = 0; i < 16; i++)
    {
        if (round_key[i] != expected[i])
        {
            return 0;
        }
    }

    return 1;
}

int main(void)
{
    lex_context_t ctx;
    gf256_t data[8] = { 0 };
    gf256_t zero[16] = { 0 };
    int i;
    int ok;

    /* FIPS-197, Appendix C.1 */
    gf256_t key_c1[16] =
    {
        0x00, 0x01, 0x02, 0x03,
        0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B,
        0x0C, 0x0D, 0x0E, 0x0F
    };

    gf256_t k10_c1[16] =
    {
        0x13, 0x11, 0x1D, 0x7F,
        0xE3, 0x94, 0x4A, 0x17,
        0xF3, 0x07, 0xA7, 0x8B,
        0x4D, 0x2B, 0x30, 0xC5
    };

    /* FIPS-197, Appendix A.1 */
    gf256_t key_a1[16] =
    {
        0x2B, 0x7E, 0x15, 0x16,
        0x28, 0xAE, 0xD2, 0xA6,
        0xAB, 0xF7, 0x15, 0x88,
        0x09, 0xCF, 0x4F, 0x3C
    };

    gf256_t k10_a1[16] =
    {
        0xD0, 0x14, 0xF9, 0xA8,
        0xC9, 0xEE, 0x25, 0x89,
        0xE1, 0x3F, 0x0C, 0xC8,
        0xB6, 0x63, 0x0C, 0xA6
    };

    gf256_t iv[16] =
    {
        0x00, 0x11, 0x22, 0x33,
        0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xAA, 0xBB,
        0xCC, 0xDD, 0xEE, 0xFF
    };

    printf("===== LEX CONTEXT UNIT TEST =====\n\n");

    /* Kiem tra du lieu dau vao */
    check("TC01 - Valid key",
          lex_validate_key(key_c1, 16) == LEX_OK);

    check("TC02 - NULL key",
          lex_validate_key(NULL, 16) == LEX_ERR_NULL_POINTER);

    check("TC03 - Key wrong length",
          lex_validate_key(key_c1, 15) == LEX_ERR_KEY_LENGTH);

    check("TC04 - Valid IV",
          lex_validate_iv(iv, 16) == LEX_OK);

    check("TC05 - NULL IV",
          lex_validate_iv(NULL, 16) == LEX_ERR_NULL_POINTER);

    check("TC06 - IV wrong length",
          lex_validate_iv(iv, 8) == LEX_ERR_IV_LENGTH);

    check("TC07 - Valid data buffer",
          lex_validate_data(data, data, 8) == LEX_OK);

    check("TC08 - NULL data buffer",
          lex_validate_data(NULL, data, 8) == LEX_ERR_NULL_POINTER);

    /* Khoi tao context */
    check("TC09 - Init context",
          lex_context_init(&ctx) == LEX_OK);

    check("TC10 - New context has no key and no IV",
          ctx.key_set == 0 && ctx.iv_set == 0 && ctx.block_count == 0);

    check("TC11 - Init NULL context",
          lex_context_init(NULL) == LEX_ERR_NULL_POINTER);

    /* Khoi tao khoa */
    check("TC12 - Set key",
          lex_context_set_key(&ctx, key_c1, 16) == LEX_OK &&
          ctx.key_set == 1);

    check("TC13 - Round key K0 is the key",
          same_bytes(&ctx.round_keys[0], key_c1));

    check("TC14 - Round key K10 (FIPS-197 C.1)",
          same_bytes(&ctx.round_keys[16 * 10], k10_c1));

    check("TC15 - Change key (FIPS-197 A.1)",
          lex_context_set_key(&ctx, key_a1, 16) == LEX_OK &&
          same_bytes(&ctx.round_keys[16 * 10], k10_a1));

    check("TC16 - Set key with wrong length",
          lex_context_set_key(&ctx, key_c1, 15) == LEX_ERR_KEY_LENGTH);

    /* Kiem tra context san sang */
    lex_context_init(&ctx);

    check("TC17 - Not ready without key",
          lex_context_check_ready(&ctx) == LEX_ERR_KEY_NOT_SET);

    lex_context_set_key(&ctx, key_c1, 16);

    check("TC18 - Not ready without IV",
          lex_context_check_ready(&ctx) == LEX_ERR_IV_NOT_SET);

    lex_iv_setup(&ctx, iv, 16);

    check("TC19 - Ready after key and IV",
          lex_context_check_ready(&ctx) == LEX_OK);

    /* Moi IV dung toi da 500 lan AES */
    ok = 1;

    for (i = 0; i < LEX_MAX_BLOCKS_PER_IV; i++)
    {
        if (lex_context_begin_block(&ctx) != LEX_OK)
        {
            ok = 0;
        }
    }

    check("TC20 - 500 blocks with one IV",
          ok && ctx.block_count == 500);

    check("TC21 - Block 501 is rejected",
          lex_context_begin_block(&ctx) == LEX_ERR_IV_EXHAUSTED);

    /* Doi khoa thi phai nap lai IV */
    lex_context_set_key(&ctx, key_a1, 16);

    check("TC22 - Changing key needs a new IV",
          lex_context_check_ready(&ctx) == LEX_ERR_IV_NOT_SET &&
          ctx.block_count == 0);

    /* Xoa context */
    lex_context_clear(&ctx);

    check("TC23 - Clear context",
          ctx.key_set == 0 && ctx.iv_set == 0 &&
          same_bytes(&ctx.round_keys[0], zero));

    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %d\n", passed + failed);
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);

    return failed == 0 ? 0 : 1;
}
