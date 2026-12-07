#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "dictionnaire.h"

void init_mot(Mot* mot) {
    mot->longueur = 0;
    mot->capacite = 2;
    mot->lettres = (char*)malloc(sizeof(char) * mot->capacite);
    if (mot->lettres == NULL) {
        printf("Erreur mémoire");
        mot->capacite = 0;
        return;
    }
    mot->lettres[0] = '\0';
}

void ajouter_lettre(Mot* mot, char lettre) {
    lettre = toupper(lettre);
    char* tmp;
    if (mot->lettres == NULL) {
        return;
    }
    if (mot->longueur + 1 >= mot->capacite) {
        mot->capacite *= 2;
        tmp = realloc(mot->lettres,
            sizeof(char) * mot->capacite);
        if (tmp == NULL) {
            mot->capacite /= 2;
            printf("Erreur mémoire");
            return;
        }
        mot->lettres = tmp;
    }
    mot->lettres[mot->longueur] = lettre;
    mot->longueur++;
    mot->lettres[mot->longueur] = '\0';
}

void supprimer_mot(Mot* mot) {
    mot->lettres = NULL;
    mot->longueur = 0;
    mot->capacite = 0;
    for (int i = 0;i < mot->longueur;++i) {
        free(mot->lettres[i]);
    }
    free(mot->lettres);
}

int mot_existe(Mot* mot) {
    FILE* fichier = fopen("ods4.txt", "r");
    char ligne[100];

    if (fichier == NULL) {
        return -1;
    }

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        /* Supprimer le retour à la ligne */
        ligne[strcspn(ligne, "\n")] = '\0';

        if (strcmp(ligne, mot->lettres) == 0) {
            fclose(fichier);
            return 1;
        }
    }

    fclose(fichier);
    return 0;
}

int lettres_existent(Mot* mot) {
    FILE* fichier = fopen("ods4.txt", "r");
    char ligne[100];

    if (fichier == NULL) {
        return -1;
    }

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        /* Supprimer le retour à la ligne */
        ligne[strcspn(ligne, "\n")] = '\0';

        if (strncmp(ligne, mot->lettres,mot->longueur) == 0) {
            fclose(fichier);
            return 1;
        }
    }

    fclose(fichier);
    return 0;
}

