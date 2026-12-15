#include <stdio.h>
#include <stdlib.h>
#include "dictionnaire.h"
#include <ctype.h>
#include <assert.h>

#pragma warning (disable:4996)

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
        tmp = (char*)realloc(mot->lettres,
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
    mot->longueur = 0;
    mot->capacite = 0;
    mot->lettres = NULL;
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

int lettres_existent(Mot* mot, Mot* lettres) {
    return(strncmp(mot->lettres, lettres->lettres, lettres->longueur) == 0);
}

void saisir_mot(Mot* mot) {
    char lettres[MAX_LETTRES];
    scanf("%s", &lettres);
    for (int i = 0; i < strlen(lettres); ++i) 
        ajouter_lettre(mot, lettres[i]);
}

void test_dictionnaire() {
    Mot mot;

    init_mot(&mot);

    assert(mot.longueur == 0);
    assert(mot.lettres[0] == '\0');

    ajouter_lettre(&mot, 'a');

    assert(mot.longueur == 1);
    assert(strcmp(mot.lettres, "A") == 0);

    ajouter_lettre(&mot, 'b');

    assert(mot.longueur == 2);
    assert(strcmp(mot.lettres, "AB") == 0);

    assert(mot.lettres[2] == '\0');

    ajouter_lettre(&mot, 'a');
    ajouter_lettre(&mot, 'c');

    assert(!mot_existe(&mot));

	Mot mot_test;
	init_mot(&mot_test);
	mot_test.lettres = "ABACA";

    assert(lettres_existent(&mot, &mot_test));

	mot_test.lettres = "ABRACADABRA";
    assert(!lettres_existent(&mot, &mot_test));

    ajouter_lettre(&mot, 'a');

    assert(strcmp(mot.lettres, "ABACA") == 0);
    assert(mot_existe(&mot));

    ajouter_lettre(&mot, 'a');

    assert(!mot_existe(&mot));

    supprimer_mot(&mot);
}
