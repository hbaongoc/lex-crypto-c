#include <stdio.h>
#include "lex/validation.h"

/* Kiem tra khoa: khong NULL va dai dung 16 byte */
lex_status_t lex_validate_key(const gf256_t *key, unsigned int key_len)
{
    if (key == NULL)
    {
        return LEX_ERR_NULL_POINTER;
    }

    if (key_len != LEX_KEY_SIZE)
    {
        return LEX_ERR_KEY_LENGTH;
    }

    return LEX_OK;
}

/* Kiem tra IV: khong NULL va dai dung 16 byte */
lex_status_t lex_validate_iv(const gf256_t *iv, unsigned int iv_len)
{
    if (iv == NULL)
    {
        return LEX_ERR_NULL_POINTER;
    }

    if (iv_len != LEX_IV_SIZE)
    {
        return LEX_ERR_IV_LENGTH;
    }

    return LEX_OK;
}

/* Kiem tra bo dem du lieu vao/ra (len = 0 thi khong can kiem tra) */
lex_status_t lex_validate_data(const gf256_t *input,
                               const gf256_t *output,
                               unsigned int len)
{
    if (len > 0 && (input == NULL || output == NULL))
    {
        return LEX_ERR_NULL_POINTER;
    }

    return LEX_OK;
}

/* Tra ve chuoi mo ta loi */
const char *lex_status_string(lex_status_t status)
{
    switch (status)
    {
        case LEX_OK:
            return "Thanh cong";

        case LEX_ERR_NULL_POINTER:
            return "Con tro NULL";

        case LEX_ERR_KEY_LENGTH:
            return "Khoa phai dai 16 byte";

        case LEX_ERR_IV_LENGTH:
            return "IV phai dai 16 byte";

        case LEX_ERR_KEY_NOT_SET:
            return "Chua nap khoa";

        case LEX_ERR_IV_NOT_SET:
            return "Chua nap IV";

        case LEX_ERR_IV_EXHAUSTED:
            return "Da dung het 500 lan AES, can IV moi";

        default:
            return "Loi khong xac dinh";
    }
}
