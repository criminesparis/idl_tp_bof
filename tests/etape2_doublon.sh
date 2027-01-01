# Deux fichiers de même contenu donnent un seul objet.
bof init
bof store bonjour.txt
bof store copie/bonjour.txt
bof store bonjour.txt
find .bof/objects -type f | sort
