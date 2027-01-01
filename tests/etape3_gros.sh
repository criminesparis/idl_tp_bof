# 2 Mo de zéros tiennent dans 2 Ko une fois compressés. La taille de l'objet
# ne donne donc pas celle du contenu.
bof init
dd if=/dev/zero of=gros bs=1024 count=2048 2>/dev/null
id=$(bof store gros)
bof cat $id | cmp - gros && echo identique
