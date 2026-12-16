#ifndef STANDARD_AES_H
#define STANDARD_AES_H

#include <stdint.h>
#include "aes/key_schedule.h"

#define AES_BLOCK_SIZE 16
#define AES_NUM_ROUNDS 10

/* Ma hoa 1 khoi 16 byte bang AES-128 chuan (10 vong), tra ve 0 neu hop le, -1 neu NULL */
int aes_encrypt_block(const uint8_t in[AES_BLOCK_SIZE],
    uint8_t out[AES_BLOCK_SIZE],
    const uint8_t round_keys[AES_ROUND_KEYS_SIZE]);

#endif