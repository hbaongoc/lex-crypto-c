#ifndef KEY_SCHEDULE_H
#define KEY_SCHEDULE_H

#include <stdint.h>

#define AES_KEY_SIZE        16
#define AES_ROUND_KEYS_SIZE 176

/* Mo rong khoa goc 16 byte thanh 11 khoa vong (176 byte), tra ve 0 neu hop le, -1 neu NULL */
int aes_key_expansion(const uint8_t key[AES_KEY_SIZE],
    uint8_t round_keys[AES_ROUND_KEYS_SIZE]);

#endif