
#ifndef AES_SBOX_H
#define AES_SBOX_H

#include "core/gf256.h"
#include <stdint.h>
#define AES_SBOX_SIZE 256

/* Thay the mot byte theo AES S-box */
gf256_t aes_sbox(gf256_t value);

/* Thay the nguoc mot byte */
gf256_t aes_inv_sbox(gf256_t value);

/* Tao bang S-box gom 256 phan tu */
void aes_sbox_generate(gf256_t table[AES_SBOX_SIZE]);

/* Tao bang Inverse S-box gom 256 phan tu */
void aes_inv_sbox_generate(gf256_t table[AES_SBOX_SIZE]);
/* Tra cuu gia tri thay the cua 1 byte trong bang S-Box chuan AES (FIPS-197) */
uint8_t aes_sbox_lookup(uint8_t byte);
#endif
