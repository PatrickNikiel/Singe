#include <stdio.h>
#include "joueur.h"
#include "partie.h"
#pragma warning (disable:4996)

void init_joueur(Joueur* joueur, int est_humain) {
	joueur->quarts = 0;
	joueur->humain = est_humain;
	Mot mot;
	init_mot(&mot);
	joueur->mot = mot;
}

void joue(Joueur* joueur, Partie* partie) {
	int numero_joueur = (partie->tour-1) % (partie->nbJoueurs) + 1;
	printf("%d%c (%s)\n", numero_joueur, joueur->humain ? 'H' : 'R', joueur->mot.lettres);
	char input;
	if (joueur->humain) {
		scanf(" %c", &input);
		if (input == '!') {
			printf("le joueur %d abandonne la manche et prend un quart de singe\n", numero_joueur);
			partie->tour = numero_joueur - 1;
			fin_de_la_manche(partie, joueur);
		}
		/*
		else if (input == '?') {

		}
		*/
		else {
			ajouter_lettre(&joueur->mot, input);
			if (mot_existe(&joueur->mot)) {
				printf("le mot %s existe et le joueur %d prend un quart de singe\n", joueur->mot.lettres, numero_joueur);
				fin_de_la_manche(partie, joueur);
			}
			else prochain_tour(partie);
		}

	}
	else prochain_tour(partie); // A modifier quand on programmera les robots.

}