#ifndef LEX_VALIDATION_H
#define LEX_VALIDATION_H

#include "core/gf256.h"

/* Do dai khoa va IV cua LEX-128 (byte) */
#define LEX_KEY_SIZE 16
#define LEX_IV_SIZE 16

/* Ma loi tra ve cua cac ham LEX */
typedef enum
{
    LEX_OK = 0,
    LEX_ERR_NULL_POINTER,       /* Con tro NULL */
    LEX_ERR_KEY_LENGTH,         /* Khoa khong dai 16 byte */
    LEX_ERR_IV_LENGTH,          /* IV khong dai 16 byte */
    LEX_ERR_KEY_NOT_SET,        /* Chua nap khoa */
    LEX_ERR_IV_NOT_SET,         /* Chua nap IV */
    LEX_ERR_IV_EXHAUSTED        /* Da dung het 500 lan AES cho IV nay */
} lex_status_t;

/* Kiem tra khoa */
lex_status_t lex_validate_key(const gf256_t *key, unsigned int key_len);

/* Kiem tra IV */
lex_status_t lex_validate_iv(const gf256_t *iv, unsigned int iv_len);

/* Kiem tra bo dem du lieu vao/ra */
lex_status_t lex_validate_data(const gf256_t *input,
                               const gf256_t *output,
                               unsigned int len);

/* Tra ve chuoi mo ta loi de in ra man hinh */
const char *lex_status_string(lex_status_t status);

#endif
