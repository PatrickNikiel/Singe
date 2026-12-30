#include <stdio.h>
#include <stdlib.h>
#include "dictionnaire.h"
#include <ctype.h>
#include <assert.h>

const char* const CHEMIN_DICTIONNAIRE = "ods4.txt";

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

void free_mot(Mot* mot) {
	mot->longueur = 0;
	mot->capacite = 0;
	mot->lettres = NULL;
	free(mot->lettres);
}

int mot_existe(Mot* mot) {
	FILE* fichier = fopen(CHEMIN_DICTIONNAIRE, "r");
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

void init_dictionnaire(Dictionnaire* dic) {
	dic->totalProbas = 0;
	dic->longueurMax = 0;
	dic->probas = (Probabilite*) malloc(sizeof(Probabilite)*MAX_LETTRES*MAX_LETTRES);

	for (int a=0; a<MAX_LETTRES; a++) {
		for (int b=0; b<MAX_LETTRES; b++) {
			dic->probas[a*MAX_LETTRES+b].precedent = 'A'+a;
			dic->probas[a*MAX_LETTRES+b].prochain = 'A'+b;
			dic->probas[a*MAX_LETTRES+b].occurences = 0;
		}
	}

	FILE* fichier = fopen(CHEMIN_DICTIONNAIRE, "r");
	char ligne[100];

	if (fichier == NULL) {
	}

	while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
		ligne[strcspn(ligne, "\n")] = '\0';
		int i = 0;
		char precedent = ligne[i];
		char prochain = ligne[i+1];
		while (prochain != '\0') {
			precedent = ligne[i];
			prochain = ligne[i+1];

			++dic->probas[(precedent-'A')*MAX_LETTRES+(prochain-'A')].occurences;
			++dic->totalProbas;
			++i;
		}
		if (i > dic->longueurMax) {
			dic->longueurMax = i;
		}
	}

	fclose(fichier);
}

char* lettres_suivante(char* mot) {
	FILE* fichier = fopen(CHEMIN_DICTIONNAIRE, "r");
	char ligne[100];
	char* resultats;
	resultats = malloc(sizeof(char)*(MAX_LETTRES+1));
	for (int i=0; i<MAX_LETTRES; i++) {
		resultats[i] = '\0';
	}

	if (fichier == NULL) {
		return resultats;
	}

	int i = 0;
	int mot_len = strlen(mot);
	while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
		i = 0;
		while (ligne[i] != '\0' && mot[i] != '\0' && ligne[i] == mot[i]) {
			i++;
		}
		if (i == 0) break;
	
		if (i >= mot_len) {
			int res_len = strlen(resultats);
			char lettre = ligne[i];
			if (res_len == 0) {
				resultats[0] = lettre;
				continue;
			}
			if (res_len > 24) {
				break;
			}
			for (int j=0; j<=res_len ;j++) {
				if (resultats[j] == lettre) {
					break;
				}
				else if (resultats[j] == '\0') {
					resultats[j] = lettre;
					break;
				}
			}
		}
	}

	fclose(fichier);
	return resultats;

}

void free_dictionnaire(Dictionnaire* dic) {
	free(dic->probas);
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

	assert(!lettres_existent(&mot_test, &mot));

	ajouter_lettre(&mot, 'a');

	assert(!strcmp(mot.lettres, "ABACA"));
	assert(mot_existe(&mot));

	ajouter_lettre(&mot, 'a');

	assert(!mot_existe(&mot));

	free_mot(&mot);
	free_mot(&mot_test);


	

	Dictionnaire dic;
	init_dictionnaire(&dic);

	assert(dic.longueurMax == 15);  // Anciennemement 16
	assert(dic.totalProbas == 3688194); // Anciennemement 4057279
	assert(dic.probas[('A'-'A')*MAX_LETTRES+'C'].occurences > 0);

	char* lettres = lettres_suivante("ACA");
	assert(strcmp(lettres, "BCDGJLNRTU")==0);
	free(lettres);

	free_dictionnaire(&dic);
	printf("Test dictionnaire reussi\n");


	return;
}
