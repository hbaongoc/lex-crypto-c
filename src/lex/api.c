#include "lex/api.h"

/* Ma hoa va giai ma deu XOR du lieu voi dong khoa */
static lex_status_t process(lex_context_t *ctx, const gf256_t *input,
                            gf256_t *output, unsigned int len)
{
    lex_status_t status = lex_validate_data(input, output, len);

    if (status != LEX_OK)
    {
        return status;
    }

    return lex_keystream_apply(ctx, input, output, len);
}

lex_status_t lex_encrypt(lex_context_t *ctx, const gf256_t *input,
                         gf256_t *output, unsigned int len)
{
    return process(ctx, input, output, len);
}

lex_status_t lex_decrypt(lex_context_t *ctx, const gf256_t *input,
                         gf256_t *output, unsigned int len)
{
    return process(ctx, input, output, len);
}
