# Un lien symbolique n'est ni indexé ni suivi. Avec stat à la place de lstat,
# le lien vers . ferait tourner le parcours sans fin.
bof init
ln -s bonjour.txt lien
ln -s . boucle
bof index
bof ls | grep -e lien -e boucle
echo fin
