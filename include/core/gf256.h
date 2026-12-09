
#ifndef GF256_H
#define GF256_H

/* Kieu du lieu phan tu GF(2^8) */
typedef unsigned char gf256_t;

/* Da thuc bat kha quy cua AES */
#define GF256_POLY 0x11B

/* Phep cong trong GF(2^8) */
gf256_t gf256_add(gf256_t a, gf256_t b);

/* Phep tru trong GF(2^8) */
gf256_t gf256_sub(gf256_t a, gf256_t b);

/* Nhan mot phan tu voi 0x02 */
gf256_t gf256_xtime(gf256_t a);

/* Phep nhan hai phan tu */
gf256_t gf256_mul(gf256_t a, gf256_t b);

/* Tinh luy thua */
gf256_t gf256_pow(gf256_t a, unsigned int n);

/* Tinh nghich dao nhan, quy uoc inv(0) = 0 */
gf256_t gf256_inv(gf256_t a);

#endif
