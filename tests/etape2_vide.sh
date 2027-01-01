# Un fichier vide donne un objet, qui ne contient que son en-tête.
bof init
id=$(bof store vide)
echo $id
git cat-file -t $id
git cat-file -s $id
