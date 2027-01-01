# Un fichier absent est une erreur. La sortie standard reste vide et le code
# de retour vaut 1.
bof hash absent.txt
echo "code $?"
