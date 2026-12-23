#ifndef LEX_API_H
#define LEX_API_H

#include "lex/iv_setup.h"
#include "lex/keystream.h"

lex_status_t lex_encrypt(lex_context_t *ctx, const gf256_t *input,
                         gf256_t *output, unsigned int len);

lex_status_t lex_decrypt(lex_context_t *ctx, const gf256_t *input,
                         gf256_t *output, unsigned int len);

#endif
