#include "aes/key_schedule.h"
#include "aes/sbox.h"
#include <stddef.h>
#include <string.h>

static const uint8_t RCON[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36
};
/* Dich vong trai 1 word (4 byte) phuc vu thuat toan mo rong khoa */
static void rot_word(uint8_t word[4]) {
    uint8_t tmp = word[0];
    word[0] = word[1];
    word[1] = word[2];
    word[2] = word[3];
    word[3] = tmp;
}

/* Thay the 4 byte trong mot word bang gia tri tuong ung trong bang S-Box */
static void sub_word(uint8_t word[4]) {
    for (int i = 0; i < 4; ++i) {
        word[i] = aes_sbox_lookup(word[i]);
    }
}
/* Mo rong khoa goc 16 byte thanh 11 khoa vong (176 byte) theo chuan AES-128 */
int aes_key_expansion(const uint8_t key[AES_KEY_SIZE],
    uint8_t round_keys[AES_ROUND_KEYS_SIZE]) {
    if (key == NULL || round_keys == NULL) {
        return -1;
    }

    memcpy(round_keys, key, AES_KEY_SIZE);

    uint8_t temp[4];
    for (int i = 4; i < 44; ++i) {
        memcpy(temp, &round_keys[(i - 1) * 4], 4);

        if (i % 4 == 0) {
            rot_word(temp);
            sub_word(temp);
            temp[0] ^= RCON[i / 4];
        }

        for (int j = 0; j < 4; ++j) {
            round_keys[i * 4 + j] = round_keys[(i - 4) * 4 + j] ^ temp[j];
        }
    }

    return 0;
}