
#ifndef LEX_ROUND_ENGINE_H
#define LEX_ROUND_ENGINE_H

#include "core/matrix_state.h"
#include "lex/extractor.h"

/* So vong moi lan chay AES-128 */
#define LEX_ROUNDS_PER_BLOCK 10

/* So round key k0..k10 */
#define LEX_NUM_ROUND_KEYS 11

/* Tong so byte round key: 11 x 16 = 176 */
#define LEX_ROUND_KEYS_SIZE (LEX_NUM_ROUND_KEYS * AES_BLOCK_SIZE)

/* So byte keystream sau 10 vong: 10 x 4 = 40 */
#define LEX_BLOCK_LEAK_SIZE (LEX_ROUNDS_PER_BLOCK * LEX_LEAK_SIZE)

/*
 * Cac phep bien doi AES ma engine can, khop chu ky voi
 * include/aes/transforms.h cua TV1. Khoi tao:
 *
 *   lex_aes_ops_t ops = { aes_sub_bytes, aes_shift_rows,
 *                         aes_mix_columns, aes_add_round_key };
 *
 * Engine goi qua con tro ham nen test duoc voi ban AES tham chieu.
 */
typedef struct
{
    void (*sub_bytes)(aes_state_t *state);
    void (*shift_rows)(aes_state_t *state);
    void (*mix_columns)(aes_state_t *state);
    void (*add_round_key)(aes_state_t *state,
                          const aes_state_t *round_key);
} lex_aes_ops_t;

/*
 * Mot vong AES: SubBytes -> ShiftRows -> (MixColumns) -> AddRoundKey.
 * round_key la 16 byte theo cot (nap vao aes_state_t bang state_load).
 * with_mix_columns = 0 thi bo qua MixColumns.
 * Tra ve 0 neu thanh cong, -1 neu tham so khong hop le.
 */
int lex_round(aes_state_t *state,
              const gf256_t round_key[AES_BLOCK_SIZE],
              int with_mix_columns,
              const lex_aes_ops_t *ops);

/*
 * Chay 10 vong lien tiep tren State, vong r (1..10) dung round key k_r
 * (round_keys[16*r .. 16*r+15]) va leak 4 byte sau moi vong.
 *
 *   whitening = 1         : XOR k0 truoc vong 1
 *   final_mix_columns = 0 : vong 10 khong co MixColumns
 *
 * LEX dung whitening = 0, final_mix_columns = 1.
 * AES-128 chuan dung whitening = 1, final_mix_columns = 0.
 * leak co the la NULL neu khong can keystream.
 * Tra ve 0 neu thanh cong, -1 neu tham so khong hop le.
 */
int lex_run_block(aes_state_t *state,
                  const gf256_t round_keys[LEX_ROUND_KEYS_SIZE],
                  int whitening,
                  int final_mix_columns,
                  const lex_aes_ops_t *ops,
                  gf256_t leak[LEX_BLOCK_LEAK_SIZE]);

/* Engine giu State va round key giua cac lan sinh keystream */
typedef struct
{
    aes_state_t state;
    gf256_t round_keys[LEX_ROUND_KEYS_SIZE];
    lex_aes_ops_t ops;
    unsigned long blocks_done;
} lex_engine_t;

/*
 * Khoi tao engine tu 11 round key (176 byte) va State ban dau
 * S = AES_K(IV) (16 byte, do buoc IV setup tao ra).
 * Tra ve 0 neu thanh cong, -1 neu tham so khong hop le.
 */
int lex_engine_init(lex_engine_t *engine,
                    const gf256_t round_keys[LEX_ROUND_KEYS_SIZE],
                    const gf256_t initial_state[AES_BLOCK_SIZE],
                    const lex_aes_ops_t *ops);

/*
 * Chay them 10 vong, cap nhat State va ghi 40 byte keystream.
 * Tra ve 0 neu thanh cong, -1 neu tham so khong hop le.
 */
int lex_engine_next_block(lex_engine_t *engine,
                          gf256_t keystream[LEX_BLOCK_LEAK_SIZE]);

#endif
