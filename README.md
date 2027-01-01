# Travaux pratiques du chapitre 5 : écrire `bof`, une boîte de fichiers

Ce dépôt contient le TP du chapitre « Git » du cours *Introduction au développement logiciel* (Mines Paris, PSL). Les transparents sont sur [la page du cours](https://www.cri.minesparis.psl.eu/people/silber/cours/2026/idl/).

Nous avons répondu en cours à une question : que contient le répertoire `.git` après un commit ? La réponse tient en un magasin d'objets adressés par leur contenu, un index et quelques références. Dans ce TP, vous écrivez `bof` (*Box of Files*), un programme en C bâti sur les mêmes idées. Une boîte de fichiers sert à répondre à une autre question : où se trouve un contenu donné et sous quels noms ?

Vos identifiants sont ceux de Git et vos objets ont le format des siens. Git sert donc de référence aux tests, comme `sh` pour le mini-shell du chapitre 4.

## Les six étapes

| Étape | Commandes | Ce que vous écrivez | La référence du test |
|---|---|---|---|
| 1 | `bof hash F` | l'identifiant du contenu d'un fichier | `git hash-object F` |
| 2 | `bof init` et `bof store F` | le magasin d'objets `.bof/objects` | `git hash-object -w F`, puis `git cat-file` relit vos objets |
| 3 | `bof cat ID` | la relecture d'un objet et le contrôle de son identifiant | `git cat-file blob ID` |
| 4 | `bof index`, `bof ls` et `bof dups` | le parcours du répertoire, l'index et les doublons | `git add -A` et `git ls-files -s` |
| 5 | `bof status` | la comparaison du répertoire à l'index, sans relire les fichiers inchangés | `git status` |
| 6 | `bof tree` | un objet tree par répertoire | `git write-tree`, puis `git ls-tree` relit vos trees |

Les étapes 1 à 3 sont attendues en séance. Les étapes 4 à 6 se terminent chez vous. La dernière partie de ce document propose des prolongements libres.

## Ce qu'il faut installer

Il faut un compilateur C, `make`, Python 3, Git et la bibliothèque zlib avec ses en-têtes. Le [guide d'installation](https://github.com/criminesparis/idl_tp_materiel/blob/main/INSTALL.md) du TP du chapitre 2 décrit l'installation des quatre premiers.

- Sous macOS, zlib est livrée avec les outils de développement.
- Sous Linux et sous WSL2, installez-la avec `sudo apt install zlib1g-dev`.
- Sous WSL2, travaillez dans votre répertoire personnel de Linux et non sous `/mnt/c`, où les droits des fichiers ne sont pas ceux de Linux.

```bash
git clone https://github.com/criminesparis/idl_tp_bof
cd idl_tp_bof
make                 # compile bof
./bof hash README.md # répond « bof: hash reste à écrire »
make check ETAPE=1   # teste l'étape 1
```

## Ce qui est fourni

- `bof.c` est le seul fichier à modifier. Il contient `main` et une fonction vide par commande, de `cmd_hash` à `cmd_tree`. Le commentaire de chaque fonction contient sa consigne.
- `sha1.h` et `sha1.c` calculent une empreinte SHA-1 avec `sha1_init`, `sha1_update` et `sha1_final`. Les données peuvent être données en plusieurs morceaux.
- `util.h` et `util.c` fournissent `die`, qui affiche une erreur et termine le processus avec le code 1, les conversions `id_to_hex` et `hex_to_id`, ainsi que `zdeflate` et `zinflate`, qui compressent et décompressent un tampon avec zlib.
- `tests/` contient les tests. Lisez `sha1.h` et `util.h` avant de commencer.

Chaque fichier `tests/etapeN_*.sh` est un script de quelques commandes. Il est lancé deux fois dans une copie neuve de `tests/data`. La première fois, la commande `bof` est votre programme. La seconde fois, c'est [`tests/bof-git`](tests/bof-git), un script d'une cinquantaine de lignes qui traduit chaque commande de `bof` en commandes de Git. Les deux sorties et les deux codes de retour doivent être identiques. Lisez le script d'un test qui échoue, car son commentaire de tête donne ce qui y est testé. Lisez aussi `tests/bof-git`, qui est la spécification la plus courte de votre programme.

Dans un script de test, les commandes `git` lisent et écrivent leurs objets dans `.bof/objects`. Un objet écrit par votre `bof` y est donc relu par Git. Tant que `bof init` n'est pas écrit, ce répertoire n'existe pas et ces commandes affichent « not a git repository ».

## Le format d'un objet

Un objet est fait d'un en-tête suivi d'un contenu. L'en-tête contient le type de l'objet, une espace, la taille du contenu en décimal et un octet nul. Pour le fichier `tests/data/bonjour.txt`, qui fait 20 octets, l'objet fait donc 28 octets :

```
b l o b ␠ 2 0 \0 B o n j o u r ,   l e   m o n d e   ! \n
└── en-tête ───┘ └────────── contenu du fichier ─────────┘
```

L'**identifiant** de l'objet est le SHA-1 de ces 28 octets, écrit en 40 chiffres hexadécimaux. Vous pouvez le calculer sans Git ni `bof` :

```bash
$ printf 'blob 20\0Bonjour, le monde !\n' | sha1sum      # shasum sous macOS
aa34c35eaabd5e04a83f62dbf7fa840d2521e383  -
$ git hash-object tests/data/bonjour.txt
aa34c35eaabd5e04a83f62dbf7fa840d2521e383
```

Dans le magasin, l'objet est le fichier `.bof/objects/aa/34c35eaabd5e04a83f62dbf7fa840d2521e383`. Les deux premiers chiffres de l'identifiant nomment un répertoire et les 38 autres nomment le fichier. Ce fichier contient les 28 octets compressés par zlib.

## Étape 1 : `bof hash`

`bof hash FICHIER` affiche l'identifiant du contenu du fichier, suivi d'un retour à la ligne.

- Ouvrez le fichier avec `open`, lisez sa taille avec `fstat` et projetez-le en mémoire avec `mmap`, en lecture seule. Le fichier se lit alors comme un tableau d'octets. C'est ce que fait git 0.01 à la ligne 87 de `update-cache.c`.
- Écrivez l'en-tête dans un tampon avec `snprintf`. Sa longueur est la valeur rendue par `snprintf` plus un, pour l'octet nul.
- Donnez l'en-tête puis le contenu à `sha1_update`. Il n'est pas nécessaire de les recopier bout à bout.
- Si le fichier ne peut pas être ouvert, appelez `die`.

Les tests contiennent deux pièges. `mmap` échoue quand la taille demandée est nulle, alors qu'un fichier vide a bien un identifiant. Un contenu binaire contient des octets nuls, donc sa taille ne se calcule pas avec `strlen`.

Deux fichiers de noms différents et de même contenu ont le même identifiant. Où le nom d'un fichier sera-t-il donc rangé ? À quoi sert la taille dans l'en-tête ?

## Étape 2 : `bof init` et `bof store`

`bof init` crée les répertoires `.bof` et `.bof/objects` avec `mkdir`. Le relancer n'est pas une erreur : quand `mkdir` échoue avec `errno` égal à `EEXIST`, le répertoire est déjà là.

`bof store FICHIER` range le contenu du fichier dans le magasin et affiche son identifiant.

- Réunissez l'en-tête et le contenu dans un tampon et compressez-le avec `zdeflate`.
- Créez le répertoire des deux premiers chiffres s'il n'existe pas.
- Écrivez les octets compressés dans un fichier temporaire de `.bof/objects`, ouvert avec `open` et les drapeaux `O_WRONLY | O_CREAT | O_EXCL`. Fermez-le, puis donnez-lui son nom définitif avec `rename`.
- `write` peut écrire moins d'octets que demandé. Appelez-le dans une boucle jusqu'au dernier octet.
- Si l'objet existe déjà, il n'y a rien à écrire, car le même identifiant désigne le même contenu.

Relisez votre objet sans `bof`, avec la bibliothèque zlib de Python :

```bash
$ ./bof init
$ ./bof store tests/data/bonjour.txt
aa34c35eaabd5e04a83f62dbf7fa840d2521e383
$ python3 -c 'import sys, zlib; sys.stdout.buffer.write(zlib.decompress(sys.stdin.buffer.read()))' \
    < .bof/objects/aa/34c35eaabd5e04a83f62dbf7fa840d2521e383 | od -c
0000000   b   l   o   b       2   0  \0   B   o   n   j   o   u   r   ,
0000020       l   e       m   o   n   d   e       !  \n
```

`rename` est atomique : un autre processus lit l'ancien état ou le nouveau, jamais un état intermédiaire. git 0.01 écrit au contraire l'objet sous son nom définitif, à la ligne 178 de `read-cache.c`. Un fichier déjà présent y vaut un objet déjà rangé. Que contient le magasin de git 0.01 si le processus est tué au milieu de l'écriture ? Que se passe-t-il quand le même fichier est rangé une seconde fois ?

## Étape 3 : `bof cat`

`bof cat ID` écrit sur la sortie standard le contenu rangé sous l'identifiant `ID`.

- Projetez le fichier de l'objet en mémoire et décompressez-le avec `zinflate`.
- L'en-tête va jusqu'au premier octet nul, à chercher avec `memchr`. Contrôlez que la taille de l'en-tête est bien celle du contenu qui suit.
- Recalculez le SHA-1 des octets décompressés. S'il diffère de `ID`, l'objet est corrompu : n'écrivez rien et appelez `die`.
- Un identifiant absent du magasin est aussi une erreur.

Le test `etape3_corrompu` remplace le fichier d'un objet par celui d'un autre. Dans ce cas, `git cat-file` écrit le mauvais contenu sans rien signaler, car Git ne recalcule l'identifiant d'un objet que dans `git fsck`. Ce test a donc sa sortie attendue dans un fichier `.attendu` et il n'est pas comparé à Git.

Un objet de 2 Ko peut contenir 2 Mo de zéros. Pourquoi `zinflate` ne peut-elle pas allouer son tampon de sortie en une seule fois ?

## Étape 4 : `bof index`, `bof ls` et `bof dups`

`bof index` dresse la liste de tous les fichiers ordinaires du répertoire courant et de ses sous-répertoires. Il l'écrit dans `.bof/index`. Les fichiers restent à leur place : rien n'est copié dans le magasin.

- Parcourez un répertoire avec `opendir`, `readdir` et `closedir`. Sautez les entrées `.` et `..`, ainsi que le répertoire `.bof`.
- Appelez `lstat` sur chaque chemin. Pour un répertoire (`S_ISDIR`), le parcours continue dedans. Un fichier ordinaire (`S_ISREG`) donne une entrée de l'index. Tout le reste est laissé de côté, liens symboliques compris.
- Une entrée garde le chemin, le mode, la taille, la date de modification et l'identifiant du contenu. Le mode vaut `100755` quand le propriétaire a le droit d'exécution (`st_mode & S_IXUSR`). Il vaut `100644` sinon.
- Le format de `.bof/index` est libre. Une ligne de texte par fichier se relit avec `cat` et suffit ici. Écrivez l'index sous un autre nom puis renommez-le, comme un objet.

`bof ls` affiche l'index. Chaque ligne contient le mode, une espace, l'identifiant, une tabulation et le chemin d'un fichier. Les lignes sont triées par chemin, dans l'ordre des octets, qui est celui de `strcmp`. Triez avec `qsort`.

```
100644 aa34c35eaabd5e04a83f62dbf7fa840d2521e383	bonjour.txt
100644 aa34c35eaabd5e04a83f62dbf7fa840d2521e383	copie/bonjour.txt
100644 92ff4b8fac05d58f0085c40d5e80da1db76cdcb7	lib-a/y.c
```

Avec `bof dups`, la question de la boîte de fichiers a sa réponse. La commande affiche chaque identifiant porté par au moins deux fichiers, suivi de leurs chemins, chacun précédé d'une tabulation. Les groupes sont dans l'ordre des identifiants et les chemins d'un groupe dans l'ordre de leurs octets.

```
aa34c35eaabd5e04a83f62dbf7fa840d2521e383
	bonjour.txt
	copie/bonjour.txt
```

Le test `etape4_lien` crée un lien symbolique vers le répertoire courant. Que fait votre parcours si vous remplacez `lstat` par `stat` ?

## Étape 5 : `bof status`

`bof status` compare le répertoire courant à l'index et affiche une ligne par différence, triée par chemin.

| Ligne | Ce qu'elle signale |
|---|---|
| `M chemin` | Le contenu ou le mode du fichier a changé. |
| `D chemin` | Le fichier est dans l'index et il a disparu du répertoire. |
| `? chemin` | Le fichier est dans le répertoire et il n'est pas dans l'index. |

L'index et le répertoire donnent deux listes triées par chemin. Parcourez-les ensemble, comme dans la fusion de deux listes triées.

Calculer un SHA-1 demande de lire tout le fichier. Dans `bof status`, ce calcul est à éviter chaque fois que c'est possible. Il l'est aussi dans `bof index` quand un index existe déjà.

- Si la taille a changé, le fichier est modifié et son contenu n'a pas à être lu.
- Si ni la taille ni la date de modification n'ont changé, le fichier est tenu pour inchangé et son contenu n'est pas lu non plus.
- Si la taille est la même et la date différente, seul le contenu permet de conclure. Recalculez alors l'identifiant.

La date de modification est dans `st.st_mtime` pour les secondes et dans `MTIME_NSEC(st)` pour les nanosecondes. C'est le rôle de la structure `cache_entry` de git 0.01, qui garde tout le résultat de `stat` à côté du SHA-1.

Sous Linux, comptez les fichiers que votre programme ouvre avec `strace -e trace=openat ./bof status`. Le test `etape5_sans_relire` retire les droits de lecture d'un fichier déjà indexé. `bof index` et `bof status` réussissent quand même si le contenu n'est pas relu.

Un fichier est modifié deux fois dans la même milliseconde sans changer de taille. `bof index` est lancé entre les deux. Qu'affiche ensuite `bof status` ? Ce cas est connu dans Git sous le nom de *racy git*.

## Étape 6 : `bof tree`

`bof tree` range dans le magasin un objet de type `tree` par répertoire de l'index et il affiche l'identifiant du tree du répertoire courant. Cet identifiant est celui de `git write-tree` pour les mêmes fichiers.

Le contenu d'un tree est une suite d'entrées sans séparateur. Chaque entrée est faite du mode en octal, d'une espace, du nom, d'un octet nul et des 20 octets de l'identifiant, en binaire et non en hexadécimal.

```
1 0 0 6 4 4 ␠ b o n j o u r . t x t \0 <20 octets>   un fichier
4 0 0 0 0 ␠ c o p i e \0 <20 octets>                 un sous-répertoire
```

- Le nom est celui de l'entrée dans son répertoire, sans le chemin qui y mène.
- L'identifiant d'un sous-répertoire est celui de son tree, qui est donc à ranger d'abord. La fonction est récursive.
- L'en-tête de l'objet est `tree`, une espace, la taille du contenu et un octet nul.
- L'index est trié par chemin, donc les fichiers d'un même sous-répertoire s'y suivent. L'ordre de leur première apparition est aussi l'ordre des entrées d'un tree dans Git. Si vous triez les noms autrement, le répertoire `lib` passera avant `lib.txt` et l'identifiant sera faux.

Vos trees sont des objets de Git. Pour les relire, créez un dépôt vide ailleurs et désignez votre magasin par une variable d'environnement :

```bash
$ ./bof index
$ git init -q /tmp/depot
$ export GIT_DIR=/tmp/depot/.git GIT_OBJECT_DIRECTORY=$PWD/.bof/objects
$ git ls-tree $(./bof tree)
100644 blob aa34c35eaabd5e04a83f62dbf7fa840d2521e383	bonjour.txt
040000 tree 5c14a534f9db7e6036019141d23a69d113127b59	copie
...
$ unset GIT_DIR GIT_OBJECT_DIRECTORY
```

Deux répertoires de même contenu ont le même tree. Que devient l'identifiant du tree de la racine quand un seul octet change dans un fichier profond ?

## Prolongements libres

Ces prolongements ne sont pas testés. Choisissez-en un, ou inventez le vôtre.

- `bof locate FICHIER` affiche tous les chemins de l'index qui ont le contenu du fichier donné, même si ce fichier est hors du répertoire indexé.
- `bof status` signale un fichier déplacé par une seule ligne `R ancien -> nouveau`, car un fichier déplacé garde son identifiant.
- `bof snapshot` range aussi tous les blobs, puis un objet `commit` qui désigne le tree. `git log` et `git archive` relisent alors votre instantané.
- `bof clean` remplace les doublons par des liens physiques créés avec `link` et il affiche la place gagnée.
- `bof verify` relit tous les objets du magasin et signale ceux dont le contenu n'a pas le bon identifiant, comme `git fsck`.

## Mémento

Chaque appel système a sa page de manuel dans la section 2, comme `man 2 mmap`. Les fonctions de bibliothèque sont dans la section 3, comme `man 3 readdir`.

| Appel | Ce qu'il fait | Ce qu'il rend |
|---|---|---|
| `open(chemin, drapeaux, droits)` | Il ouvre un fichier. Avec `O_CREAT \| O_EXCL`, il échoue si le fichier existe. | Un descripteur, ou -1 en cas d'erreur |
| `fstat(fd, &st)` | Il remplit `st` avec les attributs du fichier ouvert, dont `st_size`. | 0, ou -1 en cas d'erreur |
| `lstat(chemin, &st)` | Il fait de même pour un chemin, sans suivre un lien symbolique. | 0, ou -1 en cas d'erreur |
| `mmap(NULL, n, PROT_READ, MAP_PRIVATE, fd, 0)` | Il projette les `n` premiers octets du fichier dans la mémoire du processus. | L'adresse du premier octet, ou `MAP_FAILED` |
| `munmap(adresse, n)` | Il retire la projection. | 0, ou -1 en cas d'erreur |
| `write(fd, tampon, n)` | Il écrit au plus `n` octets. | Le nombre d'octets écrits, ou -1 |
| `mkdir(chemin, 0777)` | Il crée un répertoire. | 0, ou -1 en cas d'erreur |
| `rename(ancien, nouveau)` | Il renomme un fichier et remplace `nouveau` s'il existe, de façon atomique. | 0, ou -1 en cas d'erreur |
| `opendir(chemin)` | Il ouvre un répertoire. | Un `DIR *`, ou `NULL` |
| `readdir(d)` | Il lit l'entrée suivante, dont le nom est dans `d_name`. | Un `struct dirent *`, ou `NULL` à la fin |
| `closedir(d)` | Il ferme le répertoire. | 0, ou -1 en cas d'erreur |

Après un appel qui échoue, `strerror(errno)` donne la raison de l'échec, à passer à `die`.

## Rendu

Le rendu de ce TP sera un *patch* sur ce dépôt, obtenu avec `git diff` et envoyé par courriel à votre enseignant. Il ne doit contenir aucun fichier binaire.
