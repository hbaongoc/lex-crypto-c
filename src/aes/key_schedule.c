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