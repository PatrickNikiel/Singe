#include <stdio.h>
#include "joueur.h"
#include "partie.h"
#pragma warning (disable:4996)

void init_joueur(Joueur* joueur, int est_humain, int numero) {
	joueur->quarts = 0;
	joueur->humain = est_humain;
	joueur->numero = numero;
	Mot mot;
	init_mot(&mot);
	joueur->mot = mot;
}


void interroge(Partie* partie, Joueur* joueur) {
	Joueur* joueur_interroge = partie->joueurs[(partie->tour - 2) % partie->nbJoueurs];

	int n_joueur_interroge = joueur_interroge->numero;
	char h_joueur_interroge = joueur_interroge->humain ? 'H':'R';

	printf("%d%c, saisir le mot\n", n_joueur_interroge,h_joueur_interroge);
	Mot mot;
	init_mot(&mot);
	saisir_mot(&mot);

	Joueur* perdant = joueur_interroge;

	if (!lettres_existent(&mot, &joueur_interroge->mot)) {
		printf("le mot %s ne commence pas par les lettres attendues, le joueur %d%c prend un quart de singe\n",
				mot.lettres, n_joueur_interroge, h_joueur_interroge);
		free_mot(&mot);
	}
	else if (!mot_existe(&mot)) {
		printf("le mot %s n'existe pas, le joueur %d%c prend un quart de singe\n",
				mot.lettres, n_joueur_interroge, h_joueur_interroge);
		free_mot(&mot);
	}
	else {
		printf("le mot %s existe, le joueur %d%c prend un quart de singe\n",mot.lettres,joueur->numero,joueur->humain?'H':'R');
		free_mot(&mot);
		perdant = joueur;
	}
	fin_de_la_manche(partie, perdant);

}

void joue(Joueur* joueur, Partie* partie, char action_forcee) {
	printf("%d%c, (%s)\n", joueur->numero, joueur->humain ? 'H' : 'R', joueur->mot.lettres);
	char input = action_forcee;
	if (joueur->humain) {
		if (action_forcee == ' ') {
			scanf(" %c", &input);
		}
		if (input == '!') {
			printf("le joueur %d abandonne la manche et prend un quart de singe\n", joueur->numero);
			fin_de_la_manche(partie, joueur);
		}
		else if (input == '?') {
			interroge(partie, joueur);
		}
		else {
			ajouter_lettre(&joueur->mot, input);
			if (mot_existe(&joueur->mot)) {
				printf("le mot %s existe et le joueur %d prend un quart de singe\n", joueur->mot.lettres, joueur->numero);
				fin_de_la_manche(partie, joueur);
			}
			else prochain_tour(partie, ' ');
		}

	}
	else {
		prochain_tour(partie, ' '); // A modifier quand on programmera les robots.
	}
}

void free_joueur(Joueur* joueur) {
	free_mot(&joueur->mot);
}

void test_joueur() {

}
