#include "partie.h"
#include "dictionnaire.h"
#include "joueur.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_partie(Partie* partie, char* ordre, Dictionnaire* dic) {
	partie->state = PARTIE_ON;
	partie->ordre = ordre;
	partie->nbJoueurs = strlen(ordre);
	partie->tour = 0;
	partie->joueurs = malloc(sizeof(Joueur*) * partie->nbJoueurs);
	for (int i = 0; i < partie->nbJoueurs; i++) {
		partie->joueurs[i] = malloc(sizeof(Joueur));
		init_joueur(partie->joueurs[i], ordre[i] == 'H', i+1);
	}
}

void prochain_tour(Partie* partie, char action_forcee) {
	Joueur* actif;
	actif = partie->joueurs[partie->tour % partie->nbJoueurs];
	++partie->tour;
	joue(actif, partie, action_forcee);
}

void free_partie(Partie* partie) {
	partie->state = PARTIE_OFF;
	for (int i = 0; i < partie->nbJoueurs; ++i) {
		free_joueur(partie->joueurs[i]);
	}
	free(partie->joueurs);
}

void fin_de_la_manche(Partie* partie, Joueur* joueur) {
	joueur->quarts += 1;
	for (int i = 0; i < partie->nbJoueurs;++i) {
		if (!partie->joueurs[i]->quarts) printf("%d%c : 0; ", i + 1, partie->ordre[i]);
		else printf("%d%c : %.2f; ", i+1,partie->ordre[i], partie->joueurs[i]->quarts * 0.25);
		free_mot(&partie->joueurs[i]->mot);
	}
	printf("\n");

	if (joueur->quarts == 4) {
		printf("La partie est finie\n");
		free_partie(partie);
	}
	else {
		for (int i = 0; i < partie->nbJoueurs;++i) {
			Mot mot;
			init_mot(&mot);
			partie->joueurs[i]->mot = mot;
		}
		partie->tour =joueur->numero-1;
	}
}

void test_partie() {
	printf("DEBUT TEST - partie\n");
	//Test innitialisation
	Partie partie;
	Dictionnaire dic;
	init_dictionnaire(&dic);
	init_partie(&partie, "HH", &dic); //HH pour tester, les robot jouent aléatoirement donc les tests sont impossible
	
	assert(partie.nbJoueurs == 2);
	assert(partie.tour == 0);
	assert(partie.joueurs[0]->humain == 1);
	assert(partie.joueurs[1]->humain == 1);
	assert(partie.joueurs[0]->quarts == 0);
	assert(!strcmp("HH", partie.ordre));

	prochain_tour(&partie, 'A');
	assert(partie.tour == 1);
	prochain_tour(&partie, 'A');
	prochain_tour(&partie, 'A');


	//free_partie(&partie);
	//assert(partie.state == PARTIE_OFF);
	printf("FIN TEST - partie reussi\n");
}
