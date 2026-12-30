
#include <stdio.h>
#include "lex/round_engine.h"

/* Kiem tra du 4 phep bien doi AES */
static int ops_valid(const lex_aes_ops_t *ops)
{
    return ops != NULL &&
           ops->sub_bytes != NULL &&
           ops->shift_rows != NULL &&
           ops->mix_columns != NULL &&
           ops->add_round_key != NULL;
}

/* Mot vong AES day du (co the bo MixColumns) */
int lex_round(aes_state_t *state,
              const gf256_t round_key[AES_BLOCK_SIZE],
              int with_mix_columns,
              const lex_aes_ops_t *ops)
{
    aes_state_t key_state;

    if (state == NULL || round_key == NULL || !ops_valid(ops))
    {
        return -1;
    }

    ops->sub_bytes(state);
    ops->shift_rows(state);

    if (with_mix_columns)
    {
        ops->mix_columns(state);
    }

    /* Nap 16 byte khoa vong vao ma tran roi XOR voi State */
    state_load(&key_state, round_key);
    ops->add_round_key(state, &key_state);

    return 0;
}

/* Chay 10 vong va leak sau moi vong */
int lex_run_block(aes_state_t *state,
                  const gf256_t round_keys[LEX_ROUND_KEYS_SIZE],
                  int whitening,
                  int final_mix_columns,
                  const lex_aes_ops_t *ops,
                  gf256_t leak[LEX_BLOCK_LEAK_SIZE])
{
    aes_state_t key_state;
    unsigned int r;
    int with_mix;

    if (state == NULL || round_keys == NULL || !ops_valid(ops))
    {
        return -1;
    }

    if (whitening)
    {
        state_load(&key_state, round_keys);
        ops->add_round_key(state, &key_state);
    }

    for (r = 1; r <= LEX_ROUNDS_PER_BLOCK; r++)
    {
        with_mix = (r < LEX_ROUNDS_PER_BLOCK) || final_mix_columns;

        lex_round(state,
                  round_keys + AES_BLOCK_SIZE * r,
                  with_mix,
                  ops);

        if (leak != NULL)
        {
            lex_extract_leak(state, r, leak + LEX_LEAK_SIZE * (r - 1));
        }
    }

    return 0;
}

/* Khoi tao engine */
int lex_engine_init(lex_engine_t *engine,
                    const gf256_t round_keys[LEX_ROUND_KEYS_SIZE],
                    const gf256_t initial_state[AES_BLOCK_SIZE],
                    const lex_aes_ops_t *ops)
{
    unsigned int i;

    if (engine == NULL || round_keys == NULL ||
        initial_state == NULL || !ops_valid(ops))
    {
        return -1;
    }

    for (i = 0; i < LEX_ROUND_KEYS_SIZE; i++)
    {
        engine->round_keys[i] = round_keys[i];
    }

    state_load(&engine->state, initial_state);
    engine->ops = *ops;
    engine->blocks_done = 0;

    return 0;
}

/* Sinh 40 byte keystream tiep theo */
int lex_engine_next_block(lex_engine_t *engine,
                          gf256_t keystream[LEX_BLOCK_LEAK_SIZE])
{
    if (engine == NULL || keystream == NULL)
    {
        return -1;
    }

    if (lex_run_block(&engine->state,
                      engine->round_keys,
                      0,
                      1,
                      &engine->ops,
                      keystream) != 0)
    {
        return -1;
    }

    engine->blocks_done++;

    return 0;
}
