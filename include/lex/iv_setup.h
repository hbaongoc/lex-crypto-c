#ifndef LEX_IV_SETUP_H
#define LEX_IV_SETUP_H

#include "lex/context.h"

/* Khoi tao IV: S = AES_K(IV) va dat lai cac bo dem.
   Phai goi lex_context_set_key truoc. */
lex_status_t lex_iv_setup(lex_context_t *ctx,
                          const gf256_t *iv,
                          unsigned int iv_len);

#endif
