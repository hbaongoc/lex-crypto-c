#include <stdio.h>
#include "lex/iv_setup.h"
#include "aes/transforms.h"

/* Khoi tao IV */
lex_status_t lex_iv_setup(lex_context_t *ctx,
                          const gf256_t *iv,
                          unsigned int iv_len)
{
    lex_status_t status;

    /* 4 phep bien doi AES cua TV1, truyen cho round engine cua TV3 */
    const lex_aes_ops_t ops =
    {
        aes_sub_bytes,
        aes_shift_rows,
        aes_mix_columns,
        aes_add_round_key
    };

    if (ctx == NULL)
    {
        return LEX_ERR_NULL_POINTER;
    }

    /* Phai nap khoa truoc khi nap IV */
    if (ctx->key_set == 0)
    {
        return LEX_ERR_KEY_NOT_SET;
    }

    status = lex_validate_iv(iv, iv_len);

    if (status != LEX_OK)
    {
        return status;
    }

    /* Xoa trang thai cua IV cu */
    lex_context_reset_stream(ctx);

    /* S = AES_K(IV): chay AES-128 chuan bang lex_run_block cua TV3
       whitening = 1: XOR K0 truoc vong 1
       final_mix_columns = 0: vong 10 khong co MixColumns */
    state_load(&ctx->state, iv);

    if (lex_run_block(&ctx->state, ctx->round_keys, 1, 0, &ops, NULL) != 0)
    {
        return LEX_ERR_NULL_POINTER;
    }

    ctx->iv_set = 1;

    return LEX_OK;
}
