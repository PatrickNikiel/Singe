#include "robot.h"
#include "dictionnaire.h"
#include "mot.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>

void init_robot(Robot* rob) {
	rob->nbBluff = 0;
	rob->bluffReussis = 0;
	rob->nbDemandes = 0;
	rob->demandesReussies = 0;
}

int decision(int reussis, int total, int tour) {
	float taux = (float) reussis/(total<=0?1:total);
	taux = taux*log(tour);
	float random = (rand()%100)/100.0f;
	printf("%.2f / %.2f\n", random, 0.99f-taux);
	if (random > 0.99f-taux) {
		return 1;
	}
	return 0;
}

int doit_bluffer(Robot *robot, int tour) {
	return decision(robot->bluffReussis, robot->nbBluff, tour);
}

char bluff(Robot* rob, Dictionnaire* dic, char precedent) {

	int indice = precedent - 'A';
	int total = 0;
	for (int i = 0; i < MAX_LETTRES; i++) {
		total += dic->probas[indice * MAX_LETTRES + i].occurences;
	}
	int random = rand()%total-1;
	printf("total=%d random=%d\n", total, random);
	for (int r = 0; r < MAX_LETTRES; r++) {
		int occurrences =
			dic->probas[indice * MAX_LETTRES + r].occurences;
		printf("Lettre %c : occurrences=%d, random=%d\n",
			'A' + r, occurrences, random);
				if (random < occurrences) {
			return 'A' + r;
		}
		random -= occurrences;
	}
	return 'A';
}

void devine(const Mot* mot_depart, Mot* resultat) {
	mettre_mot(resultat, mot_depart->lettres);
	while (!mot_existe(resultat)) {
		char* lettres = lettres_suivante(resultat->lettres);
		int rnd = rand()%strlen(lettres);
		char c = lettres[rnd];
		ajouter_lettre(resultat, c);
		if (c == '!') {
			break;
		}
	}
}

int doit_demander(Robot* robot, int tour) {
	return decision(robot->demandesReussies, robot->nbDemandes, tour);
}

char complete(Robot* rob, char* mot) {
	char* lettres;
	lettres = lettres_suivante(mot);
	int len = strlen(lettres);
	int random = 0;
	if (len > 1) {
		random = rand()%(strlen(lettres)-1);
	}
	char resultat = lettres[random];
	free(lettres);
	return resultat;
}

void test_robot() {
	Robot robot;
	init_robot(&robot);
	assert(robot.bluffReussis == 0);
	assert(robot.nbBluff == 0);
	assert(robot.demandesReussies == 0);
	assert(robot.nbDemandes == 0);
	robot.nbDemandes = 5;

	Dictionnaire dic;
	init_dictionnaire(&dic);

	char choice = bluff(&robot, &dic, 'A');
	assert(choice >= 'A' && choice <= 'Z');
	
	printf("Test robot reussi\n");

}
