
#include <stdio.h>
#include "lex/extractor.h"

/* Vi tri leak cua vong le: b(0,0), b(2,0), b(0,2), b(2,2) */
static const unsigned int ODD_ROWS[LEX_LEAK_SIZE] = {0, 2, 0, 2};
static const unsigned int ODD_COLS[LEX_LEAK_SIZE] = {0, 0, 2, 2};

/* Vi tri leak cua vong chan: b(0,1), b(2,1), b(0,3), b(2,3) */
static const unsigned int EVEN_ROWS[LEX_LEAK_SIZE] = {0, 2, 0, 2};
static const unsigned int EVEN_COLS[LEX_LEAK_SIZE] = {1, 1, 3, 3};

/* Lay vi tri leak theo vong le / chan */
int lex_leak_positions(unsigned int round_no,
                       unsigned int rows[LEX_LEAK_SIZE],
                       unsigned int cols[LEX_LEAK_SIZE])
{
    const unsigned int *src_rows;
    const unsigned int *src_cols;
    unsigned int i;

    if (round_no == 0 || rows == NULL || cols == NULL)
    {
        return -1;
    }

    if (round_no % 2 == 1)
    {
        src_rows = ODD_ROWS;
        src_cols = ODD_COLS;
    }
    else
    {
        src_rows = EVEN_ROWS;
        src_cols = EVEN_COLS;
    }

    for (i = 0; i < LEX_LEAK_SIZE; i++)
    {
        rows[i] = src_rows[i];
        cols[i] = src_cols[i];
    }

    return 0;
}

/* Trich 4 byte leak tu State */
int lex_extract_leak(const aes_state_t *state,
                     unsigned int round_no,
                     gf256_t leak[LEX_LEAK_SIZE])
{
    unsigned int rows[LEX_LEAK_SIZE];
    unsigned int cols[LEX_LEAK_SIZE];
    unsigned int i;

    if (state == NULL || leak == NULL)
    {
        return -1;
    }

    if (lex_leak_positions(round_no, rows, cols) != 0)
    {
        return -1;
    }

    for (i = 0; i < LEX_LEAK_SIZE; i++)
    {
        leak[i] = state->data[rows[i]][cols[i]];
    }

    return 0;
}
