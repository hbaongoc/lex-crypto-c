
#ifndef LEX_EXTRACTOR_H
#define LEX_EXTRACTOR_H

#include "core/matrix_state.h"

/* So byte leak lay ra sau moi vong */
#define LEX_LEAK_SIZE 4

/*
 * Vi tri leak (Biryukov, "The Design of a Stream Cipher LEX"),
 * b(hang, cot) = state->data[hang][cot]:
 *   Vong le  : b(0,0), b(2,0), b(0,2), b(2,2)
 *   Vong chan: b(0,1), b(2,1), b(0,3), b(2,3)
 * Leak duoc lay SAU khi ket thuc mot vong day du (sau AddRoundKey).
 */

/*
 * Lay vi tri (hang, cot) cua 4 byte leak o vong round_no (dem tu 1).
 * Tra ve 0 neu thanh cong, -1 neu tham so khong hop le.
 */
int lex_leak_positions(unsigned int round_no,
                       unsigned int rows[LEX_LEAK_SIZE],
                       unsigned int cols[LEX_LEAK_SIZE]);

/*
 * Trich 4 byte leak tu State sau vong round_no.
 * Tra ve 0 neu thanh cong, -1 neu tham so khong hop le.
 */
int lex_extract_leak(const aes_state_t *state,
                     unsigned int round_no,
                     gf256_t leak[LEX_LEAK_SIZE]);

#endif
