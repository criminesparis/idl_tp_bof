/* util.h: fonctions de service de bof. Fourni, à ne pas modifier. */
#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>
#include <sys/stat.h>

/* Affiche « bof: » suivi du message sur la sortie d'erreur, à la manière de
 * printf, puis termine le processus avec le code 1. */
void die(const char *fmt, ...);

/* Écrit dans hex les 40 chiffres hexadécimaux des 20 octets de id, suivis
 * d'un octet nul. */
void id_to_hex(const unsigned char id[20], char hex[41]);

/* Fait l'inverse. Rend 0, ou -1 si hex n'est pas fait de 40 chiffres
 * hexadécimaux. */
int hex_to_id(const char *hex, unsigned char id[20]);

/* Compresse les n octets de in avec zlib. Rend un tampon alloué par malloc,
 * que l'appelant libère avec free, et range sa taille dans *out_len. Rend
 * NULL si la mémoire manque. */
unsigned char *zdeflate(const void *in, size_t n, size_t *out_len);

/* Décompresse les n octets de in. Rend un tampon alloué par malloc et range
 * sa taille dans *out_len. Rend NULL si in n'est pas un flux zlib complet. */
unsigned char *zinflate(const void *in, size_t n, size_t *out_len);

/* Les nanosecondes de la date de modification d'un struct stat. Les secondes
 * sont dans st.st_mtime sous Linux comme sous macOS, mais le champ des
 * nanosecondes n'a pas le même nom dans les deux systèmes. */
#ifdef __APPLE__
#define MTIME_NSEC(st) ((long long)(st).st_mtimespec.tv_nsec)
#else
#define MTIME_NSEC(st) ((long long)(st).st_mtim.tv_nsec)
#endif

#endif /* UTIL_H */
