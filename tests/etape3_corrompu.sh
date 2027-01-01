# Le fichier d'un objet est remplacé par celui d'un autre. Son contenu n'a
# plus l'identifiant de son nom. bof cat n'écrit alors rien et rend le code 1.
bof init
a=$(bof store bonjour.txt)
b=$(bof store lib.txt)
chemin() { echo ".bof/objects/$(echo $1 | cut -c1-2)/$(echo $1 | cut -c3-)"; }
cp -f "$(chemin $b)" "$(chemin $a)"
bof cat $a
echo "code $?"
