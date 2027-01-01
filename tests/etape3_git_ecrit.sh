# bof relit un objet écrit par Git.
bof init
id=$(git hash-object -w notes/Zoe.txt)
bof cat $id
