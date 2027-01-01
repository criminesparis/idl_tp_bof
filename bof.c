/* bof (Box of Files) est un index de fichiers adressés par leur contenu,
 * avec les identifiants et le format des objets de Git. Le programme est à
 * compléter en six étapes, décrites dans README.md.
 *
 *     bof hash FICHIER    étape 1   l'identifiant du contenu d'un fichier
 *     bof init            étape 2   crée le répertoire .bof
 *     bof store FICHIER   étape 2   range le contenu d'un fichier dans .bof
 *     bof cat ID          étape 3   écrit le contenu rangé sous un identifiant
 *     bof index           étape 4   dresse l'index des fichiers du répertoire
 *     bof ls              étape 4   affiche l'index
 *     bof dups            étape 4   affiche les fichiers de même contenu
 *     bof status          étape 5   affiche ce qui a changé depuis l'index
 *     bof tree            étape 6   range un objet tree par répertoire
 *
 * Lancez make check ETAPE=n pour tester les étapes 1 à n. */
#include "sha1.h"
#include "util.h"
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#define BOF_DIR ".bof"
#define OBJECTS BOF_DIR "/objects"
#define INDEX BOF_DIR "/index"

/* ------------------------------------------------------------------ */
/* Étape 1 : l'identifiant d'un contenu                                */
/* ------------------------------------------------------------------ */

/* Affiche l'identifiant du contenu du fichier path, soit 40 chiffres
 * hexadécimaux suivis d'un retour à la ligne. À vous de l'écrire.
 *
 * L'identifiant est le SHA-1 de l'en-tête « blob <taille>\0 » suivi du
 * contenu du fichier. C'est celui qu'affiche git hash-object. Si le fichier
 * ne peut pas être lu, appelez die avec un message. */
static int cmd_hash(const char *path)
{
    (void)path;
    die("hash reste à écrire");
    return 1;
}

/* ------------------------------------------------------------------ */
/* Étape 2 : le magasin d'objets                                       */
/* ------------------------------------------------------------------ */

/* Crée les répertoires .bof et .bof/objects dans le répertoire courant.
 * S'ils existent déjà, ce n'est pas une erreur. À vous de l'écrire. */
static int cmd_init(void)
{
    die("init reste à écrire");
    return 1;
}

/* Range le contenu du fichier path dans le magasin et affiche son
 * identifiant. À vous de l'écrire.
 *
 * L'objet est le fichier .bof/objects/ab/cdef... pour l'identifiant
 * abcdef... Il contient l'en-tête et le contenu, compressés ensemble par
 * zdeflate. Écrivez-le sous un nom temporaire puis renommez-le. */
static int cmd_store(const char *path)
{
    (void)path;
    die("store reste à écrire");
    return 1;
}

/* ------------------------------------------------------------------ */
/* Étape 3 : relire un objet                                           */
/* ------------------------------------------------------------------ */

/* Écrit sur la sortie standard le contenu rangé sous l'identifiant hex.
 * À vous de l'écrire.
 *
 * Décompressez le fichier de l'objet avec zinflate, sautez l'en-tête, puis
 * écrivez le contenu. Vérifiez d'abord que le SHA-1 de ce que vous avez lu
 * est bien l'identifiant demandé. En cas d'erreur, n'écrivez rien sur la
 * sortie standard et appelez die. */
static int cmd_cat(const char *hex)
{
    (void)hex;
    die("cat reste à écrire");
    return 1;
}

/* ------------------------------------------------------------------ */
/* Étape 4 : l'index des fichiers du répertoire                        */
/* ------------------------------------------------------------------ */

/* Dresse l'index de tous les fichiers ordinaires du répertoire courant et de
 * ses sous-répertoires, et l'écrit dans .bof/index. À vous de l'écrire.
 *
 * Le répertoire .bof n'est pas indexé. Un lien symbolique n'est ni indexé ni
 * suivi. Le format du fichier .bof/index est libre. Chaque entrée garde au
 * moins le chemin du fichier, son mode, sa taille, sa date de modification
 * et l'identifiant de son contenu. */
static int cmd_index(void)
{
    die("index reste à écrire");
    return 1;
}

/* Affiche l'index, une ligne par fichier, dans l'ordre des octets des
 * chemins. À vous de l'écrire. Une ligne contient le mode en octal (100644,
 * ou 100755 pour un exécutable), une espace, l'identifiant, une tabulation
 * et le chemin. */
static int cmd_ls(void)
{
    die("ls reste à écrire");
    return 1;
}

/* Affiche les groupes de fichiers de même contenu, d'après l'index. À vous
 * de l'écrire. Un groupe est une ligne avec l'identifiant, suivie d'une
 * ligne par chemin, qui commence par une tabulation. Les groupes sont dans
 * l'ordre des identifiants et les chemins d'un groupe dans l'ordre de leurs
 * octets. */
static int cmd_dups(void)
{
    die("dups reste à écrire");
    return 1;
}

/* ------------------------------------------------------------------ */
/* Étape 5 : ce qui a changé depuis l'index                            */
/* ------------------------------------------------------------------ */

/* Compare le répertoire courant à l'index et affiche une ligne par
 * différence, dans l'ordre des octets des chemins. À vous de l'écrire.
 *
 *     M chemin    le contenu ou le mode du fichier a changé
 *     D chemin    le fichier est dans l'index mais il a disparu
 *     ? chemin    le fichier n'est pas dans l'index
 *
 * Ne relisez pas le contenu d'un fichier dont ni la taille ni la date de
 * modification n'ont changé. Modifiez aussi cmd_index dans ce sens. */
static int cmd_status(void)
{
    die("status reste à écrire");
    return 1;
}

/* ------------------------------------------------------------------ */
/* Étape 6 : un objet tree par répertoire                              */
/* ------------------------------------------------------------------ */

/* Range dans le magasin un objet tree par répertoire de l'index et affiche
 * l'identifiant du tree du répertoire courant. À vous de l'écrire.
 *
 * Cet identifiant est celui que donne git write-tree pour les mêmes
 * fichiers. Le format d'un tree est décrit dans README.md. */
static int cmd_tree(void)
{
    die("tree reste à écrire");
    return 1;
}

int main(int argc, char **argv)
{
    const char *cmd = argc > 1 ? argv[1] : "";

    if (argc == 3 && !strcmp(cmd, "hash")) return cmd_hash(argv[2]);
    if (argc == 2 && !strcmp(cmd, "init")) return cmd_init();
    if (argc == 3 && !strcmp(cmd, "store")) return cmd_store(argv[2]);
    if (argc == 3 && !strcmp(cmd, "cat")) return cmd_cat(argv[2]);
    if (argc == 2 && !strcmp(cmd, "index")) return cmd_index();
    if (argc == 2 && !strcmp(cmd, "ls")) return cmd_ls();
    if (argc == 2 && !strcmp(cmd, "dups")) return cmd_dups();
    if (argc == 2 && !strcmp(cmd, "status")) return cmd_status();
    if (argc == 2 && !strcmp(cmd, "tree")) return cmd_tree();
    fputs("usage: bof hash FICHIER | init | store FICHIER | cat ID\n"
          "           | index | ls | dups | status | tree\n", stderr);
    return 2;
}
