#ifndef LEX_CONTEXT_H
#define LEX_CONTEXT_H

#include "core/matrix_state.h"
#include "lex/round_engine.h"
#include "lex/validation.h"

#define LEX_MAX_BLOCKS_PER_IV 500   /* Moi IV dung toi da 500 lan AES */

/* Cau truc LEX Context luu trang thai cua bo ma */
typedef struct
{
    /* 11 khoa vong K0..K10, moi khoa 16 byte (176 byte),
       cung dinh dang voi key schedule (TV2) va round engine (TV3) */
    gf256_t round_keys[LEX_ROUND_KEYS_SIZE];

    aes_state_t state;          /* Trang thai noi bo S */
    unsigned int block_count;   /* So lan AES da dung voi IV hien tai */

    gf256_t keystream[LEX_BLOCK_LEAK_SIZE];  /* Bo dem keystream (40 byte) */
    unsigned int keystream_pos; /* Vi tri byte tiep theo trong bo dem */
    unsigned int keystream_len; /* So byte con trong bo dem */

    int key_set;                /* 1 neu da nap khoa */
    int iv_set;                 /* 1 neu da nap IV */
} lex_context_t;

/* Khoi tao context: dua tat ca ve 0 */
lex_status_t lex_context_init(lex_context_t *ctx);

/* Khoi tao khoa: sinh 11 khoa vong tu khoa 128 bit */
lex_status_t lex_context_set_key(lex_context_t *ctx,
                                 const gf256_t *key,
                                 unsigned int key_len);

/* Kiem tra context da co khoa va IV chua */
lex_status_t lex_context_check_ready(const lex_context_t *ctx);

/* Bat dau mot lan AES moi (dung cho phan sinh keystream) */
lex_status_t lex_context_begin_block(lex_context_t *ctx);

/* Xoa trang thai cua IV hien tai, giu lai khoa */
void lex_context_reset_stream(lex_context_t *ctx);

/* Xoa toan bo context, dung khi khong can khoa nua */
void lex_context_clear(lex_context_t *ctx);

#endif
