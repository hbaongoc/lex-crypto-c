
#include "aes/sbox.h"

/* Xoay trai mot byte n bit */
static gf256_t rotl8(gf256_t value, unsigned int n)
{
    return (gf256_t)((value << n) |
                     (value >> (8 - n)));
}

/* Tinh AES S-box */
gf256_t aes_sbox(gf256_t value)
{
    gf256_t inv = gf256_inv(value);

    return (gf256_t)(inv ^
                     rotl8(inv, 1) ^
                     rotl8(inv, 2) ^
                     rotl8(inv, 3) ^
                     rotl8(inv, 4) ^
                     0x63);
}

/* Tinh AES Inverse S-box */
gf256_t aes_inv_sbox(gf256_t value)
{
    gf256_t result;

    result = (gf256_t)(rotl8(value, 1) ^
                       rotl8(value, 3) ^
                       rotl8(value, 6) ^
                       0x05);

    return gf256_inv(result);
}

/* Tao bang S-box */
void aes_sbox_generate(gf256_t table[AES_SBOX_SIZE])
{
    unsigned int i;

    for (i = 0; i < AES_SBOX_SIZE; i++)
    {
        table[i] = aes_sbox((gf256_t)i);
    }
}

/* Tao bang Inverse S-box */
void aes_inv_sbox_generate(gf256_t table[AES_SBOX_SIZE])
{
    unsigned int i;

    for (i = 0; i < AES_SBOX_SIZE; i++)
    {
        table[i] = aes_inv_sbox((gf256_t)i);
    }
}
/* Tra cuu gia tri thay the cua 1 byte trong bang S-Box chuan AES (FIPS-197) */
uint8_t aes_sbox_lookup(uint8_t byte)
{
    return (uint8_t)aes_sbox((gf256_t)byte);
}