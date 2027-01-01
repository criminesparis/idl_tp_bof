# Un fichier dont ni la taille ni la date n'ont changé n'est pas relu. Il est
# rendu illisible ici et bof index comme bof status réussissent quand même.
# Lancé par root, qui peut tout lire, ce test réussit toujours.
bof init
bof index
chmod 000 octets.bin
bof index
echo "index $?"
bof status
echo "status $?"
chmod 644 octets.bin
