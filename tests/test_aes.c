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

/* Kiem dinh ma hoa khoi AES-128 voi Test Vector NIST FIPS-197 Appendix C.1 */
static void test_aes_encrypt_appendix_c1(void) {
    const uint8_t key[AES_KEY_SIZE] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
    };
    const uint8_t plaintext[AES_BLOCK_SIZE] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
    };
    const uint8_t expected_cipher[AES_BLOCK_SIZE] = {
        0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
        0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a
    };

    uint8_t round_keys[AES_ROUND_KEYS_SIZE];
    uint8_t ciphertext[AES_BLOCK_SIZE];

    assert(aes_key_expansion(key, round_keys) == 0);
    assert(aes_encrypt_block(plaintext, ciphertext, round_keys) == 0);
    assert(memcmp(ciphertext, expected_cipher, AES_BLOCK_SIZE) == 0);

    printf("[PASS] AES-128 Encrypt NIST Appendix C.1\n");
}

/* Kiem dinh trang thai khoi tao S0 cua LEX voi Key = 0 va IV = 0 */
static void test_lex_zero_iv_setup(void) {
    const uint8_t key[AES_KEY_SIZE] = { 0 };
    const uint8_t iv[AES_BLOCK_SIZE] = { 0 };
    const uint8_t expected_s0[AES_BLOCK_SIZE] = {
        0x66, 0xe9, 0x4b, 0xd4, 0xef, 0x8a, 0x2c, 0x3b,
        0x88, 0x4c, 0xfa, 0x59, 0xca, 0x34, 0x2b, 0x2e
    };

    uint8_t round_keys[AES_ROUND_KEYS_SIZE];
    uint8_t s0[AES_BLOCK_SIZE];

    assert(aes_key_expansion(key, round_keys) == 0);
    assert(aes_encrypt_block(iv, s0, round_keys) == 0);
    assert(memcmp(s0, expected_s0, AES_BLOCK_SIZE) == 0);

    printf("[PASS] LEX IV Setup S0 (Key=0, IV=0)\n");
}

/* Kiem tra xu ly an toan khi truyen tham so NULL vao aes_encrypt_block */
static void test_aes_encrypt_null(void) {
    uint8_t buf[AES_BLOCK_SIZE] = { 0 };
    uint8_t round_keys[AES_ROUND_KEYS_SIZE] = { 0 };

    assert(aes_encrypt_block(NULL, buf, round_keys) == -1);
    assert(aes_encrypt_block(buf, NULL, round_keys) == -1);
    assert(aes_encrypt_block(buf, buf, NULL) == -1);

    printf("[PASS] AES-128 Encrypt NULL Validation\n");
}

/* Chay toan bo bo kiem thu Unit Test cho module standard_aes */
int main(void) {
    test_aes_encrypt_appendix_b();
    test_aes_encrypt_appendix_c1();
    test_lex_zero_iv_setup();
    test_aes_encrypt_null();
    printf("ALL STANDARD AES TESTS PASSED!\n");
    return 0;
}