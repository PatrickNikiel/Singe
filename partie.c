#include "partie.h"
#include "joueur.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_partie(Partie* partie, char* ordre) {
	partie->state = PARTIE_ON;
	partie->ordre = ordre;
	partie->nbJoueurs = strlen(ordre);
	partie->tour = 0;
	partie->joueurs = malloc(sizeof(Joueur*) * partie->nbJoueurs);
	for (int i = 0; i < partie->nbJoueurs; i++) {
		partie->joueurs[i] = malloc(sizeof(Joueur));
		init_joueur(partie->joueurs[i], ordre[i] == 'H');
	}
}

void prochain_tour(Partie* partie) {
	Joueur* actif;
	actif = partie->joueurs[partie->tour % strlen(partie->ordre)];
	++partie->tour;
	joue(actif, partie);
}

void free_partie(Partie* partie) {
	partie->state = PARTIE_OFF;
	for (int i = 0; i < partie->nbJoueurs; ++i) {
		free(partie->joueurs[i]);
	}
	free(partie->joueurs);
}

void fin_de_la_manche(Partie* partie, Joueur* joueur) {
	joueur->quarts += 1;
	if (joueur->quarts == 4) {
		printf("La partie est finie\n");
		free_partie(partie);
	}
	else {
		for (int i = 0; i < partie->nbJoueurs;++i) {
			printf("%d%c : %.2f; ", i+1,partie->ordre[i], partie->joueurs[i]->quarts * 0.25);
			supprimer_mot(&partie->joueurs[i]->mot);
			Mot mot;
			init_mot(&mot);
			partie->joueurs[i]->mot = mot;
		}
		printf("\n");
		partie->tour = (partie->tour - 1) % (partie->nbJoueurs);
		prochain_tour(partie);
	}
}

void test_partie() {
	Partie partie;

	init_partie(&partie, "RHRH");
	assert(partie.nbJoueurs == 4);
	assert(partie.tour == 0);
	assert(partie.joueurs[0]->quarts == 0);
	assert(partie.joueurs[0]->humain == 0);
	assert(partie.joueurs[1]->humain == 1);
	assert(partie.joueurs[3]->quarts == 0);
	assert(!strcmp("RHRH", partie.ordre));

	prochain_tour(&partie);

	//free_partie(&partie);
	//assert(partie.state == PARTIE_OFF);
}