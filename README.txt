TP - Systeme de gestion academique en C

Compilation (depuis le dossier gestion_ecole_sans_erreurs) :

gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -c src/stats.c -o build/stats.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -c src/etudiant.c -o build/etudiant.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -c src/main.c -o build/main.o
gcc build/main.o build/etudiant.o build/stats.o -o build/gestion_scolaire.exe

Execution PowerShell :
.\build\gestion_scolaire.exe

Le programme demande deux etudiants, chacun avec un matricule, un nom et quatre notes.
Les notes doivent etre comprises entre 0 et 20.
