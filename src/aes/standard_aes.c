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
/* Tron tung cot 4 byte cua ma tran trang thai tren truong GF(2^8) */
static void mix_columns(uint8_t s[AES_BLOCK_SIZE]) {
    for (int c = 0; c < 4; ++c) {
        int i = c * 4;
        uint8_t a0 = s[i], a1 = s[i + 1], a2 = s[i + 2], a3 = s[i + 3];
        uint8_t t = a0 ^ a1 ^ a2 ^ a3;
        s[i] ^= t ^ gf_mul2(a0 ^ a1);
        s[i + 1] ^= t ^ gf_mul2(a1 ^ a2);
        s[i + 2] ^= t ^ gf_mul2(a2 ^ a3);
        s[i + 3] ^= t ^ gf_mul2(a3 ^ a0);
    }
}

/* XOR ma tran trang thai 16 byte voi khoa vong tuong ung */
static void add_round_key(uint8_t state[AES_BLOCK_SIZE],
    const uint8_t round_key[AES_BLOCK_SIZE]) {
    for (int i = 0; i < AES_BLOCK_SIZE; ++i) {
        state[i] ^= round_key[i];
    }
}
/* Ma hoa 1 khoi 16 byte bang AES-128 chuan (vong 0 -> 9 day du, vong 10 khong MixColumns) */
int aes_encrypt_block(const uint8_t in[AES_BLOCK_SIZE],
    uint8_t out[AES_BLOCK_SIZE],
    const uint8_t round_keys[AES_ROUND_KEYS_SIZE]) {
    if (in == NULL || out == NULL || round_keys == NULL) {
        return -1;
    }

    uint8_t state[AES_BLOCK_SIZE];
    memcpy(state, in, AES_BLOCK_SIZE);

    add_round_key(state, &round_keys[0]);
    for (int round = 1; round < AES_NUM_ROUNDS; ++round) {
        sub_bytes(state);
        shift_rows(state);
        mix_columns(state);
        add_round_key(state, &round_keys[round * AES_BLOCK_SIZE]);
    }

    sub_bytes(state);
    shift_rows(state);
    add_round_key(state, &round_keys[AES_NUM_ROUNDS * AES_BLOCK_SIZE]);
    memcpy(out, state, AES_BLOCK_SIZE);
    return 0;
}