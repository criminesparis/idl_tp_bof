# bof init crée .bof/objects. Le relancer n'est pas une erreur.
bof init
test -d .bof/objects && echo "objects existe"
bof init
echo "code $?"
