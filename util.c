/* util.c: fonctions de service de bof. Fourni, à ne pas modifier. */
#include "util.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

void die(const char *fmt, ...)
{
    va_list ap;

    fputs("bof: ", stderr);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    exit(1);
}

void id_to_hex(const unsigned char id[20], char hex[41])
{
    static const char digits[] = "0123456789abcdef";
    int i;

    for (i = 0; i < 20; i++) {
        hex[2 * i] = digits[id[i] >> 4];
        hex[2 * i + 1] = digits[id[i] & 15];
    }
    hex[40] = '\0';
}

static int hex_digit(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

int hex_to_id(const char *hex, unsigned char id[20])
{
    int i;

    if (strlen(hex) != 40) return -1;
    for (i = 0; i < 20; i++) {
        int hi = hex_digit(hex[2 * i]), lo = hex_digit(hex[2 * i + 1]);
        if (hi < 0 || lo < 0) return -1;
        id[i] = (unsigned char)(hi << 4 | lo);
    }
    return 0;
}

unsigned char *zdeflate(const void *in, size_t n, size_t *out_len)
{
    uLongf len = compressBound(n);
    unsigned char *out = malloc(len);

    if (out == NULL || compress(out, &len, in, n) != Z_OK) {
        free(out);
        return NULL;
    }
    *out_len = len;
    return out;
}

unsigned char *zinflate(const void *in, size_t n, size_t *out_len)
{
    /* La taille des données d'origine n'est pas connue à l'avance. Le tampon
     * de sortie double donc chaque fois qu'il est plein. */
    size_t cap = 4 * n + 64;
    unsigned char *out = malloc(cap);
    z_stream z;
    int r;

    memset(&z, 0, sizeof z);
    if (out == NULL || inflateInit(&z) != Z_OK) {
        free(out);
        return NULL;
    }
    z.next_in = (Bytef *)in;
    z.avail_in = (uInt)n;
    for (;;) {
        z.next_out = out + z.total_out;
        z.avail_out = (uInt)(cap - z.total_out);
        r = inflate(&z, Z_NO_FLUSH);
        if (r == Z_STREAM_END)
            break;
        if ((r != Z_OK && r != Z_BUF_ERROR) || z.avail_out != 0) {
            /* Le flux est invalide, ou il s'arrête avant sa fin. */
            inflateEnd(&z);
            free(out);
            return NULL;
        }
        cap *= 2;
        out = realloc(out, cap);
        if (out == NULL) {
            inflateEnd(&z);
            return NULL;
        }
    }
    inflateEnd(&z);
    *out_len = z.total_out;
    return out;
}
