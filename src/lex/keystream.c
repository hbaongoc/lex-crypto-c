#include <stdio.h>
#include "lex/keystream.h"
#include "aes/transforms.h"

/* Chi sinh khoi moi khi da doc het bo dem */
static lex_status_t refill(lex_context_t *ctx)
{
    const lex_aes_ops_t ops =
    {
        aes_sub_bytes,
        aes_shift_rows,
        aes_mix_columns,
        aes_add_round_key
    };
    lex_status_t status = lex_context_begin_block(ctx);

    if (status != LEX_OK)
    {
        return status;
    }

    if (lex_run_block(&ctx->state, ctx->round_keys, 0, 1, &ops, ctx->keystream) != 0)
    {
        ctx->block_count--;
        return LEX_ERR_NULL_POINTER;
    }

    ctx->keystream_pos = 0;
    ctx->keystream_len = LEX_BLOCK_LEAK_SIZE;
    return LEX_OK;
}

lex_status_t lex_keystream_apply(lex_context_t *ctx, const gf256_t *input,
                                 gf256_t *output, unsigned int len)
{
    unsigned int i, remaining;
    gf256_t byte;
    lex_status_t status = lex_context_check_ready(ctx);

    if (status != LEX_OK)
    {
        return status;
    }

    if (len > 0 && output == NULL)
    {
        return LEX_ERR_NULL_POINTER;
    }

    /* Tinh ca phan chua doc trong khoi hien tai */
    remaining = (LEX_MAX_BLOCKS_PER_IV - ctx->block_count) * LEX_BLOCK_LEAK_SIZE;
    if (len > remaining + ctx->keystream_len)
    {
        return LEX_ERR_IV_EXHAUSTED;
    }

    for (i = 0; i < len; i++)
    {
        if (ctx->keystream_len == 0)
        {
            status = refill(ctx);
            if (status != LEX_OK)
            {
                return status;
            }
        }

        byte = ctx->keystream[ctx->keystream_pos];
        /* Khi chi doc keystream thi bo qua phep XOR */
        if (input != NULL)
        {
            byte ^= input[i];
        }

        output[i] = byte;
        ctx->keystream_pos++;
        ctx->keystream_len--;
    }

    return LEX_OK;
}

lex_status_t lex_keystream_read(lex_context_t *ctx, gf256_t *output,
                                unsigned int len)
{
    return lex_keystream_apply(ctx, NULL, output, len);
}
