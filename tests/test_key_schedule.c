#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "aes/key_schedule.h"

/* Kiem dinh mo rong khoa AES-128 voi Test Vector NIST FIPS-197 Appendix B */
static void test_key_schedule_appendix_b(void) {
    const uint8_t key[AES_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t expected_rk1[AES_KEY_SIZE] = {
        0xa0, 0xfa, 0xfe, 0x17, 0x88, 0x54, 0x2c, 0xb1,
        0x23, 0xa3, 0x39, 0x39, 0x2a, 0x6c, 0x76, 0x05
    };
    const uint8_t expected_rk10[AES_KEY_SIZE] = {
        0xd0, 0x14, 0xf9, 0xa8, 0xc9, 0xee, 0x25, 0x89,
        0xe1, 0x3f, 0x0c, 0xc8, 0xb6, 0x63, 0x0c, 0xa6
    };

    uint8_t round_keys[AES_ROUND_KEYS_SIZE];

    assert(aes_key_expansion(key, round_keys) == 0);
    assert(memcmp(&round_keys[0], key, AES_KEY_SIZE) == 0);
    assert(memcmp(&round_keys[16], expected_rk1, AES_KEY_SIZE) == 0);
    assert(memcmp(&round_keys[160], expected_rk10, AES_KEY_SIZE) == 0);

    printf("[PASS] Key Schedule NIST Appendix B\n");
}
/* Kiem dinh mo rong khoa AES-128 voi Test Vector NIST FIPS-197 Appendix C.1 */
static void test_key_schedule_appendix_c1(void) {
    const uint8_t key[AES_KEY_SIZE] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
    };
    const uint8_t expected_rk1[AES_KEY_SIZE] = {
        0xd6, 0xaa, 0x74, 0xfd, 0xd2, 0xaf, 0x72, 0xfa,
        0xda, 0xa6, 0x78, 0xf1, 0xd6, 0xab, 0x76, 0xfe
    };
    const uint8_t expected_rk10[AES_KEY_SIZE] = {
        0x13, 0x11, 0x1d, 0x7f, 0xe3, 0x94, 0x4a, 0x17,
        0xf3, 0x07, 0xa7, 0x8b, 0x4d, 0x2b, 0x30, 0xc5
    };

    uint8_t round_keys[AES_ROUND_KEYS_SIZE];

    assert(aes_key_expansion(key, round_keys) == 0);
    assert(memcmp(&round_keys[16], expected_rk1, AES_KEY_SIZE) == 0);
    assert(memcmp(&round_keys[160], expected_rk10, AES_KEY_SIZE) == 0);

    printf("[PASS] Key Schedule NIST Appendix C.1\n");
}

/* Kiem tra xu ly an toan khi truyen tham so NULL vao aes_key_expansion */
static void test_key_schedule_null(void) {
    uint8_t key[AES_KEY_SIZE] = { 0 };
    uint8_t round_keys[AES_ROUND_KEYS_SIZE] = { 0 };

    assert(aes_key_expansion(NULL, round_keys) == -1);
    assert(aes_key_expansion(key, NULL) == -1);

    printf("[PASS] Key Schedule NULL Validation\n");
}

/* Chay toan bo bo kiem thu Unit Test cho module key_schedule */
int main(void) {
    test_key_schedule_appendix_b();
    test_key_schedule_appendix_c1();
    test_key_schedule_null();
    printf("ALL KEY SCHEDULE TESTS PASSED!\n");
    return 0;
}