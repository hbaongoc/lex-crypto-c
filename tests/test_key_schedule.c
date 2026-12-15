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

/* Chay bo kiem thu Unit Test cho module key_schedule */
int main(void) {
    test_key_schedule_appendix_b();
    printf("ALL KEY SCHEDULE TESTS PASSED!\n");
    return 0;
}