# Un second bof index remplace le premier: un fichier supprimé quitte l'index
# et un fichier créé y entre.
bof init
bof index
rm bonjour.txt
mkdir -p neuf/sous
echo neuf > neuf/sous/n.txt
bof index
bof ls
