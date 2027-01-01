# Un identifiant inconnu est une erreur, de même qu'un texte qui n'est pas un
# identifiant.
bof init
bof cat 0123456789abcdef0123456789abcdef01234567
echo "code $?"
bof cat bonjour
echo "code $?"
