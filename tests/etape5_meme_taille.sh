# Le contenu change mais pas la taille. Le changement ne se lit que dans la
# date de modification.
printf AAAA > f.txt
bof init
bof index
sleep 1
printf BBBB > f.txt
bof status
