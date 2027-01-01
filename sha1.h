/* sha1.h: calcul d'une empreinte SHA-1 (FIPS 180-4). Fourni, à ne pas modifier.
 *
 * L'empreinte se calcule en trois temps. Les données peuvent être données en
 * plusieurs morceaux, ce qui évite de les recopier bout à bout:
 *
 *     struct sha1 s;
 *     unsigned char id[20];
 *     sha1_init(&s);
 *     sha1_update(&s, debut, taille_du_debut);
 *     sha1_update(&s, suite, taille_de_la_suite);
 *     sha1_final(&s, id);
 */
#ifndef SHA1_H
#define SHA1_H

#include <stddef.h>
#include <stdint.h>

struct sha1 {
    uint32_t h[5];              /* l'état, soit cinq mots de 32 bits */
    uint64_t len;               /* le nombre d'octets déjà donnés */
    unsigned char buf[64];      /* le bloc en cours de remplissage */
};

void sha1_init(struct sha1 *s);
void sha1_update(struct sha1 *s, const void *data, size_t n);
void sha1_final(struct sha1 *s, unsigned char id[20]);

#endif /* SHA1_H */
