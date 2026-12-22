#ifndef LEX_KEYSTREAM_H
#define LEX_KEYSTREAM_H

#include "lex/context.h"

lex_status_t lex_keystream_read(lex_context_t *ctx, gf256_t *output,
                                unsigned int len);

lex_status_t lex_keystream_apply(lex_context_t *ctx, const gf256_t *input,
                                 gf256_t *output, unsigned int len);

#endif
