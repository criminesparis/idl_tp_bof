# La date change mais pas le contenu, donc le fichier n'est pas modifié.
bof init
bof index
sleep 1
touch bonjour.txt lib/x.c
bof status
echo "code $?"
