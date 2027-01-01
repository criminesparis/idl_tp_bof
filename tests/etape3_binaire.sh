# Le contenu rendu est identique à l'octet près, octets nuls compris.
bof init
id=$(bof store octets.bin)
bof cat $id | cmp - octets.bin && echo identique
