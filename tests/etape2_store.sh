# L'objet est rangé sous .bof/objects/ab/cdef... pour l'identifiant abcdef...
bof init
bof store bonjour.txt
bof store lib/x.c
find .bof/objects -type f | sort
