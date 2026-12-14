#ifndef SBOX_H
#define SBOX_H

#include <stdint.h>

extern const uint8_t AES_SBOX[256];

/* Tra cuu gia tri thay the cua 1 byte trong bang S-Box chuan AES (FIPS-197) */
uint8_t aes_sbox_lookup(uint8_t byte);

#endif