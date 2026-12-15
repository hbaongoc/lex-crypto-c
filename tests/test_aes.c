#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "aes/key_schedule.h"
#include "aes/standard_aes.h"

/* Kiem dinh ma hoa khoi AES-128 voi Test Vector NIST FIPS-197 Appendix B */
static void test_aes_encrypt_appendix_b(void) {
    const uint8_t key[AES_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t plaintext[AES_BLOCK_SIZE] = {
        0x32, 0x43, 0xf6, 0xa8, 0x88, 0x5a, 0x30, 0x8d,
        0x31, 0x31, 0x98, 0xa2, 0xe0, 0x37, 0x07, 0x34
    };
    const uint8_t expected_cipher[AES_BLOCK_SIZE] = {
        0x39, 0x25, 0x84, 0x1d, 0x02, 0xdc, 0x09, 0xfb,
        0xdc, 0x11, 0x85, 0x97, 0x19, 0x6a, 0x0b, 0x32
    };

    uint8_t round_keys[AES_ROUND_KEYS_SIZE];
    uint8_t ciphertext[AES_BLOCK_SIZE];

    assert(aes_key_expansion(key, round_keys) == 0);
    assert(aes_encrypt_block(plaintext, ciphertext, round_keys) == 0);
    assert(memcmp(ciphertext, expected_cipher, AES_BLOCK_SIZE) == 0);

    printf("[PASS] AES-128 Encrypt NIST Appendix B\n");
}

/* Chay bo kiem thu Unit Test cho module standard_aes */
int main(void) {
    test_aes_encrypt_appendix_b();
    printf("ALL STANDARD AES TESTS PASSED!\n");
    return 0;
}