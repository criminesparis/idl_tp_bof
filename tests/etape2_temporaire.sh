# Aucun fichier temporaire ne reste dans .bof après le rangement.
bof init
dd if=/dev/zero of=gros bs=1024 count=2048 2>/dev/null
bof store gros
bof store bonjour.txt
find .bof -type f | sort
