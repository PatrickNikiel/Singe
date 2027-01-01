#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "dictionnaire.h"
#include "mot.h"

const char* const CHEMIN_DICTIONNAIRE = "ods4.txt";

#pragma warning (disable:4996)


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
	if (dic->probas == NULL) {
		printf("Echec allocation mémoire");
	}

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
	for (int i=0; i<MAX_LETTRES+1; i++) {
		resultats[i] = '\0';
	}
	if (fichier == NULL) {
		return resultats;
	}

	int i = 0;
	int mot_len = strlen(mot);
	if (mot_len == 0) {
		for (int i=0; i<MAX_LETTRES; i++) {
			resultats[i] = 'A'+i;
		}
		fclose(fichier);
		return resultats;
	}

	while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
		i = 0;
		while (ligne[i] != '\0' && mot[i] != '\0' && ligne[i] == mot[i]) { //Tant que le mot est le même est qu'aucun des deux se finis
			i++;
		}
		if (i == 0) break; //On arrete si on depasse la premiere lettre (dictionnaire alphabétique)
	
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

	if (strlen(resultats) <= 0) {
		resultats[0] = '!';
	}
	return resultats;

}

void free_dictionnaire(Dictionnaire* dic) {
	free(dic->probas);
}

void test_dictionnaire() {
	
	Dictionnaire dic;
	init_dictionnaire(&dic);

	assert(dic.longueurMax == 15);
	assert(dic.totalProbas == 3688194);
	assert(dic.probas[('A'-'A')*MAX_LETTRES+'C'].occurences > 0);

	char* lettres = lettres_suivante("ACA");
	printf("%s", lettres);
	assert(strcmp(lettres, "BCDGJLNRTU")==0);
	free(lettres);
	lettres = lettres_suivante("ZC");
	assert(strcmp(lettres, "!")==0);
	free(lettres);

	free_dictionnaire(&dic);
	printf("Test dictionnaire reussi\n");
}
