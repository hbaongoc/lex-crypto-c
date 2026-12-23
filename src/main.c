#include <stdio.h>
#include "lex/api.h"

int main(void)
{
    lex_context_t ctx;
    gf256_t key[LEX_KEY_SIZE] = {0};
    gf256_t iv[LEX_IV_SIZE] = {0};
    const gf256_t message[] = "Hello LEX!";
    gf256_t encrypted[sizeof(message) - 1];
    gf256_t decrypted[sizeof(message)] = {0};
    unsigned int len = sizeof(message) - 1;
    unsigned int i;

    lex_context_init(&ctx);
    if (lex_context_set_key(&ctx, key, sizeof(key)) != LEX_OK ||
        lex_iv_setup(&ctx, iv, sizeof(iv)) != LEX_OK ||
        lex_encrypt(&ctx, message, encrypted, len) != LEX_OK ||
        /* Nap lai IV de giai ma tu dau dong khoa */
        lex_iv_setup(&ctx, iv, sizeof(iv)) != LEX_OK ||
        lex_decrypt(&ctx, encrypted, decrypted, len) != LEX_OK)
    {
        lex_context_clear(&ctx);
        printf("LEX demo failed.\n");
        return 1;
    }

    printf("Plaintext : %s\n", message);
    printf("Ciphertext:");
    for (i = 0; i < len; i++)
    {
        printf(" %02X", (unsigned int)encrypted[i]);
    }
    printf("\nDecrypted : %s\n", decrypted);
    lex_context_clear(&ctx);
    return 0;
}
