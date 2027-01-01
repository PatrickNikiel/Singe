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
	Mot mot;
	init_mot(&mot);
	partie->mot = mot;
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
	free(partie->joueurs);
}

void fin_de_la_manche(Partie* partie, Joueur* joueur) {
	joueur->quarts += 1;
	free_mot(&partie->mot);
	for (int i = 0; i < partie->nbJoueurs;++i) {
		if (!partie->joueurs[i]->quarts) printf("%d%c : 0; ", i + 1, partie->ordre[i]);
		else printf("%d%c : %.2f; ", i+1,partie->ordre[i], partie->joueurs[i]->quarts * 0.25);
	}
	printf("\n");

	if (joueur->quarts == 4) {
		printf("La partie est finie\n");
		free_partie(partie);
	}
	else {
		Mot mot;
		init_mot(&mot);
		partie->mot = mot;
		partie->tour =joueur->numero-1;
	}
}

void test_partie() {
	printf("DEBUT TEST - partie\n");
	//Test innitialisation
	Partie partie;
	Dictionnaire dic;
	init_dictionnaire(&dic);
	init_partie(&partie, "RR", &dic); //HH pour tester, les robot jouent aléatoirement donc les tests sont impossible
									  
	assert(partie.nbJoueurs == 2);
	assert(partie.tour == 0);
	assert(partie.joueurs[0]->humain == 0);
	assert(partie.joueurs[1]->humain == 0);
	assert(partie.joueurs[0]->quarts == 0);
	assert(!strcmp("RR", partie.ordre));

	//Premier tour
	prochain_tour(&partie, 'A');
	assert(partie.tour == 1);
	prochain_tour(&partie, 'A');
	assert(partie.joueurs[1]->quarts == 1);
	//Deuxième tour
	prochain_tour(&partie, 'A');
	prochain_tour(&partie, '?');
	assert(partie.joueurs[0]->quarts == 1);
	//Troisième tour
	prochain_tour(&partie, 'B');
	prochain_tour(&partie, 'L');
	prochain_tour(&partie, 'U'); //Bluff, ne devrait pas finir la manche
	prochain_tour(&partie, 'G');
	prochain_tour(&partie, 'U');
	prochain_tour(&partie, 'E');
	printf("Adresse dic.probas : %p\n", (void*)dic.probas);
	prochain_tour(&partie, '?'); //Impossibilité de trouver
	assert(partie.state == PARTIE_OFF);
	free_partie(&partie);
	printf("FIN TEST - partie reussi\n");
}
