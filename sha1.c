/* sha1.c: l'algorithme SHA-1, écrit d'après la norme FIPS 180-4. Fourni.
 *
 * Les données sont découpées en blocs de 64 octets. Chaque bloc modifie un
 * état de 160 bits par 80 tours de rotations, de sommes et de fonctions
 * logiques. L'empreinte est l'état obtenu après le dernier bloc. */
#include "sha1.h"
#include <string.h>

static uint32_t rol(uint32_t x, int n)
{
    return (x << n) | (x >> (32 - n));
}

/* Applique un bloc de 64 octets à l'état. */
static void sha1_block(struct sha1 *s, const unsigned char *p)
{
    uint32_t w[80], a, b, c, d, e, f, k, t;
    int i;

    for (i = 0; i < 16; i++)
        w[i] = (uint32_t)p[4 * i] << 24 | (uint32_t)p[4 * i + 1] << 16
             | (uint32_t)p[4 * i + 2] << 8 | (uint32_t)p[4 * i + 3];
    for (; i < 80; i++)
        w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);

    a = s->h[0]; b = s->h[1]; c = s->h[2]; d = s->h[3]; e = s->h[4];
    for (i = 0; i < 80; i++) {
        if (i < 20)      { f = (b & c) | (~b & d);          k = 0x5A827999; }
        else if (i < 40) { f = b ^ c ^ d;                   k = 0x6ED9EBA1; }
        else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
        else             { f = b ^ c ^ d;                   k = 0xCA62C1D6; }
        t = rol(a, 5) + f + e + k + w[i];
        e = d; d = c; c = rol(b, 30); b = a; a = t;
    }
    s->h[0] += a; s->h[1] += b; s->h[2] += c; s->h[3] += d; s->h[4] += e;
}

void sha1_init(struct sha1 *s)
{
    s->h[0] = 0x67452301; s->h[1] = 0xEFCDAB89; s->h[2] = 0x98BADCFE;
    s->h[3] = 0x10325476; s->h[4] = 0xC3D2E1F0;
    s->len = 0;
}

void sha1_update(struct sha1 *s, const void *data, size_t n)
{
    const unsigned char *p = data;
    size_t fill = s->len % 64;      /* octets déjà présents dans buf */

    s->len += n;
    if (fill) {
        size_t take = 64 - fill;
        if (take > n) take = n;
        memcpy(s->buf + fill, p, take);
        p += take;
        n -= take;
        if (fill + take < 64) return;
        sha1_block(s, s->buf);
    }
    for (; n >= 64; p += 64, n -= 64)
        sha1_block(s, p);
    memcpy(s->buf, p, n);
}

void sha1_final(struct sha1 *s, unsigned char id[20])
{
    /* Le message est complété par un bit à 1, des zéros et sa longueur en
     * bits sur 64 bits, pour finir sur un bloc entier. */
    static const unsigned char pad[64] = { 0x80 };
    uint64_t bits = s->len * 8;
    size_t fill = s->len % 64;
    unsigned char lenb[8];
    int i;

    for (i = 0; i < 8; i++)
        lenb[i] = (unsigned char)(bits >> (56 - 8 * i));
    sha1_update(s, pad, (fill < 56 ? 56 : 120) - fill);
    sha1_update(s, lenb, 8);
    for (i = 0; i < 20; i++)
        id[i] = (unsigned char)(s->h[i / 4] >> (24 - 8 * (i % 4)));
}
