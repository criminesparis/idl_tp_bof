# Git relit un objet écrit par bof: il a le bon type, la bonne taille et le
# bon contenu.
bof init
id=$(bof store octets.bin)
git cat-file -t $id
git cat-file -s $id
git cat-file blob $id | cmp - octets.bin && echo identique
