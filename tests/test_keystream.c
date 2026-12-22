#include <stdio.h>
#include "lex/api.h"
#include "aes/transforms.h"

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
    gf256_t data[81] = {0};
    gf256_t expected[81] = {0};
    unsigned int i;
    gf256_t last_byte;
    gf256_t before[2];
    lex_engine_t engine;
    gf256_t initial[AES_BLOCK_SIZE];
    const lex_aes_ops_t ops =
    {
        aes_sub_bytes, aes_shift_rows, aes_mix_columns, aes_add_round_key
    };

    lex_context_init(&ctx);
    check("TC01 - Missing key",
          lex_keystream_read(&ctx, data, 1) == LEX_ERR_KEY_NOT_SET);
    lex_context_set_key(&ctx, key, sizeof(key));
    check("TC02 - Missing IV",
          lex_keystream_read(&ctx, data, 1) == LEX_ERR_IV_NOT_SET);
    lex_iv_setup(&ctx, iv, sizeof(iv));
    state_store(&ctx.state, initial);
    lex_engine_init(&engine, ctx.round_keys, initial, &ops);

    check("TC03 - Empty read",
          lex_keystream_read(&ctx, NULL, 0) == LEX_OK && ctx.block_count == 0);
    check("TC04 - Missing output",
          lex_keystream_read(&ctx, NULL, 1) == LEX_ERR_NULL_POINTER &&
          ctx.block_count == 0);
    /* Doc 39 byte, de lai 1 byte cho lan doc sau */
    check("TC05 - Keep unused bytes",
          lex_keystream_read(&ctx, data, 39) == LEX_OK &&
          ctx.keystream_pos == 39 && ctx.keystream_len == 1);
    check("TC06 - Finish first block",
          lex_keystream_read(&ctx, data + 39, 1) == LEX_OK &&
          ctx.block_count == 1 && ctx.keystream_len == 0);
    check("TC07 - Match TV3 engine",
          lex_engine_next_block(&engine, expected) == 0 &&
          same_bytes(data, expected, 40));
    check("TC08 - Cross block boundary",
          lex_keystream_read(&ctx, data + 40, 41) == LEX_OK &&
          ctx.block_count == 3 && ctx.keystream_len == 39 &&
          lex_engine_next_block(&engine, expected + 40) == 0 &&
          same_bytes(data + 40, expected + 40, 40));

    lex_iv_setup(&ctx, iv, sizeof(iv));
    check("TC09 - Split reads match one read",
          lex_keystream_read(&ctx, expected, 81) == LEX_OK &&
          same_bytes(data, expected, 81));

    lex_iv_setup(&ctx, iv, sizeof(iv));
    /* Doc het 499 khoi roi lay 39 byte cua khoi cuoi */
    for (i = 0; i < LEX_MAX_BLOCKS_PER_IV - 1; i++)
    {
        if (lex_keystream_read(&ctx, data, LEX_BLOCK_LEAK_SIZE) != LEX_OK)
        {
            break;
        }
    }
    check("TC10 - Start last block",
          i == LEX_MAX_BLOCKS_PER_IV - 1 &&
          lex_keystream_read(&ctx, data, LEX_BLOCK_LEAK_SIZE - 1) == LEX_OK &&
          ctx.block_count == LEX_MAX_BLOCKS_PER_IV && ctx.keystream_len == 1);

    /* Neu yeu cau qua so byte con lai thi khong ghi de du lieu */
    last_byte = ctx.keystream[LEX_BLOCK_LEAK_SIZE - 1];
    before[0] = data[0];
    before[1] = data[1];
    check("TC11 - Reject oversized read without changes",
          lex_keystream_read(&ctx, data, 2) == LEX_ERR_IV_EXHAUSTED &&
          ctx.keystream_len == 1 && same_bytes(data, before, 2));
    check("TC12 - Read last byte",
          lex_keystream_read(&ctx, data, 1) == LEX_OK && data[0] == last_byte);
    check("TC13 - IV exhausted",
          lex_keystream_read(&ctx, data, 1) == LEX_ERR_IV_EXHAUSTED);

    lex_context_clear(&ctx);
    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %d\n", passed + failed);
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);
    return failed == 0 ? 0 : 1;
}
