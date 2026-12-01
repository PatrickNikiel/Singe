#include <stdio.h>
#include <stdlib.h>
#include "dictionnaire.h"

void init_mot(Mot* mot) {
    mot->longueur = 0;
    mot->capacite = 2;
    mot->lettres = malloc(sizeof(char) * mot->capacite);
    if (mot->lettres == NULL) {
        printf("Erreur mémoire");
        mot->capacite = 0;
        return;
    }
    mot->lettres[0] = '\0';
}

void ajouter_lettre(Mot* mot, char lettre) {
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
    free(mot->lettres);
}

