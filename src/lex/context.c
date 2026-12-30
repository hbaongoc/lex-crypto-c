#include <stdio.h>
#include "lex/context.h"
#include "aes/key_schedule.h"

/* Khoi tao context */
lex_status_t lex_context_init(lex_context_t *ctx)
{
    if (ctx == NULL)
    {
        return LEX_ERR_NULL_POINTER;
    }

    lex_context_clear(ctx);

    return LEX_OK;
}

/* Khoi tao khoa */
lex_status_t lex_context_set_key(lex_context_t *ctx,
                                 const gf256_t *key,
                                 unsigned int key_len)
{
    lex_status_t status;

    if (ctx == NULL)
    {
        return LEX_ERR_NULL_POINTER;
    }

    status = lex_validate_key(key, key_len);

    if (status != LEX_OK)
    {
        return status;
    }

    /* Sinh 11 khoa vong K0..K10 = 176 byte (Key Expansion cua TV2) */
    if (aes_key_expansion(key, ctx->round_keys) != 0)
    {
        return LEX_ERR_NULL_POINTER;
    }

    ctx->key_set = 1;

    /* Doi khoa thi phai nap lai IV */
    lex_context_reset_stream(ctx);

    return LEX_OK;
}

/* Kiem tra context da san sang sinh keystream */
lex_status_t lex_context_check_ready(const lex_context_t *ctx)
{
    if (ctx == NULL)
    {
        return LEX_ERR_NULL_POINTER;
    }

    if (ctx->key_set == 0)
    {
        return LEX_ERR_KEY_NOT_SET;
    }

    if (ctx->iv_set == 0)
    {
        return LEX_ERR_IV_NOT_SET;
    }

    return LEX_OK;
}

/* Bat dau mot lan AES moi */
lex_status_t lex_context_begin_block(lex_context_t *ctx)
{
    lex_status_t status;

    status = lex_context_check_ready(ctx);

    if (status != LEX_OK)
    {
        return status;
    }

    /* Moi IV chi duoc dung toi da 500 lan AES */
    if (ctx->block_count >= LEX_MAX_BLOCKS_PER_IV)
    {
        return LEX_ERR_IV_EXHAUSTED;
    }

    ctx->block_count++;

    return LEX_OK;
}

/* Xoa trang thai cua IV hien tai */
void lex_context_reset_stream(lex_context_t *ctx)
{
    int i;

    if (ctx == NULL)
    {
        return;
    }

    state_clear(&ctx->state);

    for (i = 0; i < LEX_BLOCK_LEAK_SIZE; i++)
    {
        ctx->keystream[i] = 0;
    }

    ctx->block_count = 0;
    ctx->keystream_pos = 0;
    ctx->keystream_len = 0;
    ctx->iv_set = 0;
}

/* Xoa toan bo context */
void lex_context_clear(lex_context_t *ctx)
{
    unsigned char *p;
    unsigned int i;

    if (ctx == NULL)
    {
        return;
    }

    /* Ghi 0 vao tung byte (khong dung memset vi de bai
       chi cho dung stdio.h va math.h) */
    p = (unsigned char *)ctx;

    for (i = 0; i < sizeof(lex_context_t); i++)
    {
        p[i] = 0;
    }
}
