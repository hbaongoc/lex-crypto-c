
#include "core/gf256.h"

/* Phep cong trong GF(2^8) */
gf256_t gf256_add(gf256_t a, gf256_t b)
{
    return a ^ b;
}

/* Phep tru trong GF(2^8) */
gf256_t gf256_sub(gf256_t a, gf256_t b)
{
    return a ^ b;
}

/* Nhan voi 0x02 va rut gon theo da thuc AES */
gf256_t gf256_xtime(gf256_t a)
{
    unsigned int result = (unsigned int)a << 1;

    if (a & 0x80)
    {
        result ^= GF256_POLY;
    }

    return (gf256_t)result;
}

/* Phep nhan hai phan tu GF(2^8) */
gf256_t gf256_mul(gf256_t a, gf256_t b)
{
    gf256_t result = 0;
    unsigned int i;

    for (i = 0; i < 8; i++)
    {
        if (b & 0x01)
        {
            result ^= a;
        }

        a = gf256_xtime(a);
        b >>= 1;
    }

    return result;
}

/* Tinh luy thua bang phuong phap binh phuong va nhan */
gf256_t gf256_pow(gf256_t a, unsigned int n)
{
    gf256_t result = 1;

    while (n > 0)
    {
        if (n & 1)
        {
            result = gf256_mul(result, a);
        }

        a = gf256_mul(a, a);
        n >>= 1;
    }

    return result;
}

/* Tinh nghich dao nhan: a^254 */
gf256_t gf256_inv(gf256_t a)
{
    if (a == 0)
    {
        return 0;
    }

    return gf256_pow(a, 254);
}
