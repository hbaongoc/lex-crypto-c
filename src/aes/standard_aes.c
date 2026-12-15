#include "aes/standard_aes.h"
#include "aes/sbox.h"
#include <stddef.h>
#include <string.h>

/* Nhan 1 byte voi 0x02 tren truong huu han GF(2^8) */
static uint8_t gf_mul2(uint8_t x) {
    return (uint8_t)((x << 1) ^ ((x & 0x80) ? 0x1B : 0x00));
}