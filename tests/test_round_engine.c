
#include <stdio.h>
#include "core/gf256.h"
#include "core/matrix_state.h"
#include "aes/transforms.h"
#include "lex/extractor.h"
#include "lex/round_engine.h"

/*
 * Test nay tu cai dat AES tham chieu (ref_*) doc lap voi code TV1,
 * doi chieu voi FIPS-197 Appendix C.1, roi kiem tra engine chay
 * dung voi aes/transforms.c that cua TV1 (TC09).
 * Key schedule (TV2) chua co nen test tu mo rong khoa (ref_expand_key).
 */

static unsigned int passed = 0;
static unsigned int failed = 0;

static gf256_t sbox[256];

/* Kiem tra ket qua test case */
static void check(const char *name, int condition)
{
    if (condition)
    {
        printf("[PASS] %s\n", name);
        passed++;
    }
    else
    {
        printf("[FAIL] %s\n", name);
        failed++;
    }
}

/* So sanh hai mang byte */
static int bytes_equal(const gf256_t *a,
                       const gf256_t *b,
                       unsigned int n)
{
    unsigned int i;

    for (i = 0; i < n; i++)
    {
        if (a[i] != b[i])
        {
            return 0;
        }
    }

    return 1;
}

/* In mang byte duoi dang hexadecimal */
static void print_hex(const char *label,
                      const gf256_t *data,
                      unsigned int n)
{
    unsigned int i;

    printf("%s", label);

    for (i = 0; i < n; i++)
    {
        printf("%02X", (unsigned int)data[i]);
    }

    printf("\n");
}

/* ---------------- AES tham chieu (chi dung trong test) ---------------- */

/* S-box = nghich dao GF(2^8) + bien doi affine */
static void ref_build_sbox(void)
{
    unsigned int x, i;
    gf256_t inv, s;

    for (x = 0; x < 256; x++)
    {
        inv = gf256_inv((gf256_t)x);
        s = inv;

        for (i = 1; i <= 4; i++)
        {
            s ^= (gf256_t)((inv << i) | (inv >> (8 - i)));
        }

        sbox[x] = (gf256_t)(s ^ 0x63);
    }
}

static void ref_sub_bytes(aes_state_t *state)
{
    unsigned int r, c;

    for (r = 0; r < AES_STATE_ROWS; r++)
    {
        for (c = 0; c < AES_STATE_COLS; c++)
        {
            state->data[r][c] = sbox[state->data[r][c]];
        }
    }
}

/* Hang r dich trai r o */
static void ref_shift_rows(aes_state_t *state)
{
    aes_state_t tmp;
    unsigned int r, c;

    state_copy(&tmp, state);

    for (r = 0; r < AES_STATE_ROWS; r++)
    {
        for (c = 0; c < AES_STATE_COLS; c++)
        {
            state->data[r][c] = tmp.data[r][(c + r) % 4];
        }
    }
}

static void ref_mix_columns(aes_state_t *state)
{
    gf256_t a0, a1, a2, a3;
    unsigned int c;

    for (c = 0; c < AES_STATE_COLS; c++)
    {
        a0 = state->data[0][c];
        a1 = state->data[1][c];
        a2 = state->data[2][c];
        a3 = state->data[3][c];

        state->data[0][c] = gf256_mul(a0, 2) ^ gf256_mul(a1, 3) ^ a2 ^ a3;
        state->data[1][c] = a0 ^ gf256_mul(a1, 2) ^ gf256_mul(a2, 3) ^ a3;
        state->data[2][c] = a0 ^ a1 ^ gf256_mul(a2, 2) ^ gf256_mul(a3, 3);
        state->data[3][c] = gf256_mul(a0, 3) ^ a1 ^ a2 ^ gf256_mul(a3, 2);
    }
}

static void ref_add_round_key(aes_state_t *state,
                              const aes_state_t *round_key)
{
    unsigned int r, c;

    for (r = 0; r < AES_STATE_ROWS; r++)
    {
        for (c = 0; c < AES_STATE_COLS; c++)
        {
            state->data[r][c] ^= round_key->data[r][c];
        }
    }
}

/* XOR State voi 16 byte khoa vong theo cot: key[4c + r] */
static void ref_add_key_bytes(aes_state_t *state,
                              const gf256_t round_key[AES_BLOCK_SIZE])
{
    aes_state_t key_state;

    state_load(&key_state, round_key);
    ref_add_round_key(state, &key_state);
}

/* AES-128 key expansion: 16 byte key -> 176 byte round key */
static void ref_expand_key(const gf256_t key[AES_BLOCK_SIZE],
                           gf256_t w[LEX_ROUND_KEYS_SIZE])
{
    gf256_t temp[4], t;
    gf256_t rcon = 0x01;
    unsigned int i, j;

    for (i = 0; i < AES_BLOCK_SIZE; i++)
    {
        w[i] = key[i];
    }

    for (i = 4; i < 4 * LEX_NUM_ROUND_KEYS; i++)
    {
        for (j = 0; j < 4; j++)
        {
            temp[j] = w[4 * (i - 1) + j];
        }

        if (i % 4 == 0)
        {
            /* RotWord */
            t = temp[0];
            temp[0] = temp[1];
            temp[1] = temp[2];
            temp[2] = temp[3];
            temp[3] = t;

            /* SubWord + Rcon */
            for (j = 0; j < 4; j++)
            {
                temp[j] = sbox[temp[j]];
            }

            temp[0] ^= rcon;
            rcon = gf256_xtime(rcon);
        }

        for (j = 0; j < 4; j++)
        {
            w[4 * i + j] = w[4 * (i - 4) + j] ^ temp[j];
        }
    }
}

static const lex_aes_ops_t REF_OPS =
{
    ref_sub_bytes,
    ref_shift_rows,
    ref_mix_columns,
    ref_add_round_key
};

/* ------------------------------ Test --------------------------------- */

int main(void)
{
    /* FIPS-197 Appendix C.1 */
    const gf256_t key[AES_BLOCK_SIZE] =
    {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F
    };

    const gf256_t plaintext[AES_BLOCK_SIZE] =
    {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF
    };

    const gf256_t ciphertext[AES_BLOCK_SIZE] =
    {
        0x69, 0xC4, 0xE0, 0xD8, 0x6A, 0x7B, 0x04, 0x30,
        0xD8, 0xCD, 0xB7, 0x80, 0x70, 0xB4, 0xC5, 0x5A
    };

    const gf256_t round1_out[AES_BLOCK_SIZE] =
    {
        0x89, 0xD8, 0x10, 0xE8, 0x85, 0x5A, 0xCE, 0x68,
        0x2D, 0x18, 0x43, 0xD8, 0xCB, 0x12, 0x8F, 0xE4
    };

    const gf256_t first_leaks[8] =
    {
        0x89, 0x10, 0x2D, 0x43, 0x55, 0xD7, 0x1F, 0x63
    };

    gf256_t rk[LEX_ROUND_KEYS_SIZE];
    gf256_t leak[LEX_BLOCK_LEAK_SIZE];
    gf256_t expected[LEX_BLOCK_LEAK_SIZE * 2];
    gf256_t keystream[LEX_BLOCK_LEAK_SIZE * 2];
    gf256_t out[AES_BLOCK_SIZE];
    gf256_t out2[AES_BLOCK_SIZE];

    aes_state_t s;
    aes_state_t s2;
    lex_engine_t engine;
    lex_engine_t engine2;
    lex_aes_ops_t bad_ops;

    /* Cach TV4 se khoi tao ops tu code TV1 */
    const lex_aes_ops_t team_ops =
    {
        aes_sub_bytes,
        aes_shift_rows,
        aes_mix_columns,
        aes_add_round_key
    };

    unsigned int r, i;
    int ret;

    ref_build_sbox();
    ref_expand_key(key, rk);

    printf("===== LEX ROUND ENGINE UNIT TEST =====\n\n");

    /* TC01: whitening + bo MixColumns vong cuoi = AES-128 chuan */
    state_load(&s, plaintext);
    ret = lex_run_block(&s, rk, 1, 0, &REF_OPS, leak);
    state_store(&s, out);

    check("TC01 - Standard AES mode gives FIPS-197 ciphertext",
          ret == 0 && bytes_equal(out, ciphertext, AES_BLOCK_SIZE));

    /* TC02: Leak cua vong 1 va vong 2 */
    check("TC02 - First leaks = 89 10 2D 43 55 D7 1F 63",
          bytes_equal(leak, first_leaks, 8));

    /* TC03: Mot vong don */
    state_load(&s, plaintext);
    ref_add_key_bytes(&s, rk);
    ret = lex_round(&s, rk + AES_BLOCK_SIZE, 1, &REF_OPS);
    state_store(&s, out);

    check("TC03 - Single round matches FIPS-197 round 1",
          ret == 0 && bytes_equal(out, round1_out, AES_BLOCK_SIZE));

    /* TC04: Che do LEX so voi vong lap tinh tay */
    state_load(&s, plaintext);
    lex_run_block(&s, rk, 0, 1, &REF_OPS, leak);

    state_load(&s2, plaintext);

    for (r = 1; r <= LEX_ROUNDS_PER_BLOCK; r++)
    {
        ref_sub_bytes(&s2);
        ref_shift_rows(&s2);
        ref_mix_columns(&s2);
        ref_add_key_bytes(&s2, rk + AES_BLOCK_SIZE * r);

        i = LEX_LEAK_SIZE * (r - 1);

        if (r % 2 == 1)
        {
            expected[i + 0] = s2.data[0][0];
            expected[i + 1] = s2.data[2][0];
            expected[i + 2] = s2.data[0][2];
            expected[i + 3] = s2.data[2][2];
        }
        else
        {
            expected[i + 0] = s2.data[0][1];
            expected[i + 1] = s2.data[2][1];
            expected[i + 2] = s2.data[0][3];
            expected[i + 3] = s2.data[2][3];
        }
    }

    state_store(&s, out);
    state_store(&s2, out2);

    check("TC04 - LEX mode matches manual loop",
          bytes_equal(leak, expected, LEX_BLOCK_LEAK_SIZE) &&
          bytes_equal(out, out2, AES_BLOCK_SIZE));

    print_hex("       LEX keystream (40 byte): ", leak, LEX_BLOCK_LEAK_SIZE);

    /* TC05: Engine noi State qua 2 block */
    lex_engine_init(&engine, rk, plaintext, &REF_OPS);
    lex_engine_next_block(&engine, keystream);
    lex_engine_next_block(&engine, keystream + LEX_BLOCK_LEAK_SIZE);

    state_load(&s, plaintext);
    lex_run_block(&s, rk, 0, 1, &REF_OPS, expected);
    lex_run_block(&s, rk, 0, 1, &REF_OPS, expected + LEX_BLOCK_LEAK_SIZE);

    state_store(&engine.state, out);
    state_store(&s, out2);

    check("TC05 - Engine chains State across blocks",
          bytes_equal(keystream, expected, 2 * LEX_BLOCK_LEAK_SIZE) &&
          bytes_equal(out, out2, AES_BLOCK_SIZE) &&
          engine.blocks_done == 2);

    /* TC06: Cung dau vao -> cung keystream, khac IV -> khac keystream */
    lex_engine_init(&engine, rk, plaintext, &REF_OPS);
    lex_engine_init(&engine2, rk, plaintext, &REF_OPS);
    lex_engine_next_block(&engine, keystream);
    lex_engine_next_block(&engine2, expected);
    i = bytes_equal(keystream, expected, LEX_BLOCK_LEAK_SIZE);

    lex_engine_init(&engine2, rk, ciphertext, &REF_OPS);
    lex_engine_next_block(&engine2, expected);

    check("TC06 - Deterministic and IV sensitive",
          i && !bytes_equal(keystream, expected, LEX_BLOCK_LEAK_SIZE));

    /* TC07: leak = NULL van chay va cho cung State */
    state_load(&s, plaintext);
    state_load(&s2, plaintext);
    lex_run_block(&s, rk, 0, 1, &REF_OPS, leak);
    ret = lex_run_block(&s2, rk, 0, 1, &REF_OPS, NULL);
    state_store(&s, out);
    state_store(&s2, out2);

    check("TC07 - NULL leak buffer allowed",
          ret == 0 && bytes_equal(out, out2, AES_BLOCK_SIZE));

    /* TC08: Tham so khong hop le */
    bad_ops = REF_OPS;
    bad_ops.mix_columns = NULL;

    check("TC08 - Invalid arguments rejected",
          lex_round(NULL, rk, 1, &REF_OPS) == -1 &&
          lex_round(&s, rk, 1, &bad_ops) == -1 &&
          lex_run_block(&s, NULL, 0, 1, &REF_OPS, leak) == -1 &&
          lex_run_block(&s, rk, 0, 1, NULL, leak) == -1 &&
          lex_engine_init(NULL, rk, plaintext, &REF_OPS) == -1 &&
          lex_engine_init(&engine, rk, plaintext, &bad_ops) == -1 &&
          lex_engine_next_block(&engine2, NULL) == -1 &&
          lex_engine_next_block(NULL, keystream) == -1);

    /* TC09: Engine chay voi aes/transforms.c that cua TV1 */
    state_load(&s, plaintext);
    ret = lex_run_block(&s, rk, 1, 0, &team_ops, NULL);
    state_store(&s, out);
    i = (ret == 0) && bytes_equal(out, ciphertext, AES_BLOCK_SIZE);

    lex_engine_init(&engine, rk, plaintext, &REF_OPS);
    lex_engine_init(&engine2, rk, plaintext, &team_ops);
    lex_engine_next_block(&engine, keystream);
    lex_engine_next_block(&engine2, expected);

    check("TC09 - Works with TV1 aes_* transforms",
          i && bytes_equal(keystream, expected, LEX_BLOCK_LEAK_SIZE));

    printf("\n===== TEST SUMMARY =====\n");
    printf("Total : %u\n", passed + failed);
    printf("Passed: %u\n", passed);
    printf("Failed: %u\n", failed);

    return failed == 0 ? 0 : 1;
}
