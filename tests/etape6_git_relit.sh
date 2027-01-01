# Git relit les trees écrits par bof et git ls-tree en liste tous les fichiers.
bof init
bof index
id=$(bof tree)
git cat-file -t $id
git ls-tree -r $id
