# D marque un fichier disparu et ? un fichier absent de l'index. Les lignes
# sont triées par chemin.
bof init
bof index
rm lib/x.c vide
echo neuf > neuf.txt
mkdir -p notes/2027
echo neuf > notes/2027/janvier.txt
echo plus >> lib.txt
bof status
