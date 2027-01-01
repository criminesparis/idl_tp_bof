# Un fichier de 2 Mo, plus grand que les tampons habituels.
dd if=/dev/zero of=gros bs=1024 count=2048 2>/dev/null
bof hash gros
