#include "aes/standard_aes.h"
#include "aes/sbox.h"
#include <stddef.h>
#include <string.h>

/* Nhan 1 byte voi 0x02 tren truong huu han GF(2^8) */
static uint8_t gf_mul2(uint8_t x) {
    return (uint8_t)((x << 1) ^ ((x & 0x80) ? 0x1B : 0x00));
}
/* Thay the toan bo 16 byte cua mang trang thai state qua bang S-Box */
static void sub_bytes(uint8_t state[AES_BLOCK_SIZE]) {
    for (int i = 0; i < AES_BLOCK_SIZE; ++i) {
        state[i] = aes_sbox_lookup(state[i]);
    }
}

/* Dich vong trai tung hang cua ma tran trang thai 4x4 theo thu tu column-major */
static void shift_rows(uint8_t s[AES_BLOCK_SIZE]) {
    uint8_t t;
    t = s[1]; s[1] = s[5]; s[5] = s[9]; s[9] = s[13]; s[13] = t;
    t = s[2]; s[2] = s[10]; s[10] = t;
    t = s[6]; s[6] = s[14]; s[14] = t;
    t = s[15]; s[15] = s[11]; s[11] = s[7]; s[7] = s[3]; s[3] = t;
}