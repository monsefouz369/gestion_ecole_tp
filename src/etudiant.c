#include <stdio.h>
#include "etudiant.h"
#include "stats.h"

void afficher_etudiant(const Etudiant *etudiant)
{
    int i;
    double moyenne;

    if (etudiant == NULL) {
        return;
    }

    printf("\n====================================\n");
    printf("          FICHE ETUDIANT\n");
    printf("====================================\n");
    printf("Matricule : %d\n", etudiant->matricule);
    printf("Nom       : %s\n", etudiant->nom);

    for (i = 0; i < NB_NOTES_MAX; i++) {
        printf("Note %d    : %.2f/20\n", i + 1, etudiant->notes[i]);
    }

    moyenne = calculer_moyenne(etudiant->notes, NB_NOTES_MAX);

    printf("------------------------------------\n");
    printf("Moyenne   : %.2f/20\n", moyenne);
    printf("Mention   : %s\n", determiner_mention(moyenne));
    printf("====================================\n");
}
