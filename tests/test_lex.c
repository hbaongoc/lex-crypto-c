#include <stdio.h>
#include "lex/api.h"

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

static int same_bytes(const gf256_t *a, const gf256_t *b, unsigned int len)
{
    unsigned int i;

    for (i = 0; i < len; i++)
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
    lex_context_t ctx;
    gf256_t key[LEX_KEY_SIZE] = {1};
    gf256_t iv[LEX_IV_SIZE] = {2};
    /* Du lieu dai hon 2 khoi dung 1 byte */
    gf256_t input[2 * LEX_BLOCK_LEAK_SIZE + 1];
    gf256_t encrypted[sizeof(input)] = {0};
    gf256_t output[sizeof(input)] = {0};
    unsigned int i;

    for (i = 0; i < sizeof(input); i++)
    {
        input[i] = (gf256_t)i;
    }

    input[0] = 0xFF;
    input[sizeof(input) - 1] = 0;

    lex_context_init(&ctx);
    check("TC01 - Null context",
          lex_encrypt(NULL, input, output, 1) == LEX_ERR_NULL_POINTER);
    check("TC02 - Missing key",
          lex_encrypt(&ctx, input, output, 1) == LEX_ERR_KEY_NOT_SET);
    lex_context_set_key(&ctx, key, sizeof(key));
    check("TC03 - Missing IV",
          lex_decrypt(&ctx, input, output, 1) == LEX_ERR_IV_NOT_SET);
    lex_iv_setup(&ctx, iv, sizeof(iv));
    check("TC04 - Empty input",
          lex_encrypt(&ctx, NULL, NULL, 0) == LEX_OK && ctx.block_count == 0);
    check("TC05 - Null input",
          lex_encrypt(&ctx, NULL, output, 1) == LEX_ERR_NULL_POINTER);
    check("TC06 - Null output",
          lex_decrypt(&ctx, input, NULL, 1) == LEX_ERR_NULL_POINTER &&
          ctx.block_count == 0);
    check("TC07 - Encrypt binary data",
          lex_encrypt(&ctx, input, encrypted, sizeof(input)) == LEX_OK &&
          !same_bytes(input, encrypted, sizeof(input)));

    lex_iv_setup(&ctx, iv, sizeof(iv));
    check("TC08 - Recover original data",
          lex_decrypt(&ctx, encrypted, output, sizeof(input)) == LEX_OK &&
          same_bytes(input, output, sizeof(input)));

    lex_iv_setup(&ctx, iv, sizeof(iv));
    /* Chia ban ro thanh hai phan de so voi ma hoa mot lan */
    check("TC09 - Split encryption",
          lex_encrypt(&ctx, input, output, 7) == LEX_OK &&
          lex_encrypt(&ctx, input + 7, output + 7, sizeof(input) - 7) == LEX_OK &&
          same_bytes(output, encrypted, sizeof(input)));

    lex_iv_setup(&ctx, iv, sizeof(iv));
    check("TC10 - In-place decryption",
          lex_decrypt(&ctx, output, output, sizeof(input)) == LEX_OK &&
          same_bytes(input, output, sizeof(input)));

    lex_iv_setup(&ctx, iv, sizeof(iv));
    /* Doc truoc 1 byte, ma hoa tiep tu byte thu hai */
    check("TC11 - Shared stream position",
          lex_keystream_read(&ctx, output, 1) == LEX_OK &&
          lex_encrypt(&ctx, input + 1, output + 1, sizeof(input) - 1) == LEX_OK &&
          output[0] == (encrypted[0] ^ input[0]) &&
          same_bytes(output + 1, encrypted + 1, sizeof(input) - 1));

    lex_context_set_key(&ctx, key, sizeof(key));
    check("TC12 - Key setup resets stream",
          lex_encrypt(&ctx, input, output, 1) == LEX_ERR_IV_NOT_SET &&
          ctx.keystream_len == 0);

    lex_context_clear(&ctx);
    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %d\n", passed + failed);
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);
    return failed == 0 ? 0 : 1;
}
