# Sans doublon, bof dups n'affiche rien.
bof init
rm -r copie aussi_vide.txt
bof index
bof dups
echo "code $?"
