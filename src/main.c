#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "etudiant.h"

#define NB_ETUDIANTS 2
#define TAILLE_LIGNE 128

static int lire_ligne(const char *message, char *buffer, size_t taille)
{
    size_t longueur;

    printf("%s", message);

    if (fgets(buffer, (int)taille, stdin) == NULL) {
        return 0;
    }

    longueur = strlen(buffer);

    if (longueur > 0 && buffer[longueur - 1] == '\n') {
        buffer[longueur - 1] = '\0';
    } else {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
            /* Vider le reste de la ligne. */
        }
    }

    return 1;
}

static int saisir_entier(const char *message, int *valeur)
{
    char ligne[TAILLE_LIGNE];
    char *fin;
    long nombre;

    for (;;) {
        if (!lire_ligne(message, ligne, sizeof(ligne))) {
            return 0;
        }

        errno = 0;
        nombre = strtol(ligne, &fin, 10);

        while (*fin == ' ' || *fin == '\t') {
            fin++;
        }

        if (ligne[0] != '\0' && *fin == '\0' &&
            errno == 0 && nombre >= 1 && nombre <= 2147483647L) {
            *valeur = (int)nombre;
            return 1;
        }

        printf("Erreur : entrez un entier positif valide.\n");
    }
}

static int saisir_note(int numero, double *note)
{
    char ligne[TAILLE_LIGNE];
    char *fin;
    double nombre;

    for (;;) {
        char message[40];
        (void)snprintf(message, sizeof(message), "Note %d (0 a 20) : ", numero);

        if (!lire_ligne(message, ligne, sizeof(ligne))) {
            return 0;
        }

        errno = 0;
        nombre = strtod(ligne, &fin);

        while (*fin == ' ' || *fin == '\t') {
            fin++;
        }

        if (ligne[0] != '\0' && *fin == '\0' && errno == 0 &&
            nombre >= 0.0 && nombre <= 20.0) {
            *note = nombre;
            return 1;
        }

        printf("Erreur : la note doit etre un nombre entre 0 et 20.\n");
    }
}

static int saisir_etudiant(Etudiant *etudiant, int numero)
{
    int i;

    printf("\n--- Saisie de l'etudiant %d ---\n", numero);

    if (!saisir_entier("Matricule (entier positif) : ", &etudiant->matricule)) {
        return 0;
    }

    for (;;) {
        if (!lire_ligne("Nom : ", etudiant->nom, sizeof(etudiant->nom))) {
            return 0;
        }

        if (etudiant->nom[0] != '\0') {
            break;
        }

        printf("Erreur : le nom ne peut pas etre vide.\n");
    }

    for (i = 0; i < NB_NOTES_MAX; i++) {
        if (!saisir_note(i + 1, &etudiant->notes[i])) {
            return 0;
        }
    }

    return 1;
}

int main(void)
{
    Etudiant etudiants[NB_ETUDIANTS];
    int i;

    printf("====================================\n");
    printf("     SYSTEME DE GESTION ACADEMIQUE\n");
    printf("====================================\n");

    for (i = 0; i < NB_ETUDIANTS; i++) {
        if (!saisir_etudiant(&etudiants[i], i + 1)) {
            printf("\nFin de saisie : entree interrompue.\n");
            return 1;
        }
    }

    printf("\n\n========== RESULTATS ==========\n");

    for (i = 0; i < NB_ETUDIANTS; i++) {
        afficher_etudiant(&etudiants[i]);
    }

    return 0;
}
