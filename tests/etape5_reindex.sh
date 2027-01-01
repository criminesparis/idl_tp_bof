# Après un nouveau bof index, il n'y a plus de différence.
bof init
bof index
sleep 1
printf BBBB > bonjour.txt
rm vide
echo neuf > neuf.txt
bof index
bof status
bof ls
