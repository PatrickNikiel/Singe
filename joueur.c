#include <stdio.h>
#include "joueur.h"
#include "dictionnaire.h"
#include "mot.h"
#include "partie.h"
#include "robot.h"
#pragma warning (disable:4996)

void init_joueur(Joueur* joueur, int est_humain, int numero) {
	joueur->quarts = 0;
	joueur->humain = est_humain;
	joueur->numero = numero;
	init_robot(&joueur->robot);
}


void interroge(Partie* partie, Joueur* joueur) {
	Joueur* joueur_interroge = partie->joueurs[(partie->tour - 2) % partie->nbJoueurs];

	int n_joueur_interroge = joueur_interroge->numero;
	char h_joueur_interroge = joueur_interroge->humain ? 'H':'R';

	printf("%d%c, saisir le mot\n", n_joueur_interroge,h_joueur_interroge);
	Mot mot;
	init_mot(&mot);
	if (joueur_interroge->humain) {
		saisir_mot(&mot);
	}
	else {
		devine(&partie->mot, &mot);
		char prec = mot.lettres[mot.longueur-1];
		if (mot.longueur > 1 && prec=='!') {
			mot.lettres[mot.longueur-1] = bluff(&joueur_interroge->robot, partie->dic, mot.lettres[mot.longueur-2]);
		}
		printf("%s\n", mot.lettres);
	}

	Joueur* perdant = joueur_interroge;

	if (!joueur->humain) {
		++joueur->robot.nbDemandes;
	}
	if (!lettres_existent(&mot, &partie->mot)) {
		printf("le mot %s ne commence pas par les lettres attendues, le joueur %d%c prend un quart de singe\n",
				mot.lettres, n_joueur_interroge, h_joueur_interroge);
		if (!joueur->humain) {
			++joueur->robot.demandesReussies;
		}
	}
	else if (!mot_existe(&mot)) {
		printf("le mot %s n'existe pas, le joueur %d%c prend un quart de singe\n",
				mot.lettres, n_joueur_interroge, h_joueur_interroge);
		if (!joueur->humain) {
			++joueur->robot.demandesReussies;
		}
	}
	else {
		printf("le mot %s existe, le joueur %d%c prend un quart de singe\n",mot.lettres,joueur->numero,joueur->humain?'H':'R');
		perdant = joueur;
	}

	free_mot(&mot);
	fin_de_la_manche(partie, perdant);

}

void joue(Joueur* joueur, Partie* partie, char action_forcee) {
	printf("%d%c, (%s)\n", joueur->numero, joueur->humain ? 'H' : 'R', partie->mot.lettres);
	char input = action_forcee;
	if (action_forcee == ' ') {
		do {
			if (joueur->humain) {
				scanf(" %c", &input);
			}
			else {
				if (doit_demander(&joueur->robot, partie->tour)) {
					input = '?';
				}
				else {
					if (doit_bluffer(&joueur->robot, partie->tour) && partie->mot.longueur>0) {
						input = bluff(&joueur->robot, partie->dic, partie->mot.lettres[partie->mot.longueur]);
					}
					else {
						input = complete(&joueur->robot, partie->mot.lettres);
					}
				}
				printf("%c\n", input);
			}
		} while (input == '?' && partie->mot.longueur <= 0);
	}

	if (input == '!') {
		printf("le joueur %d abandonne la manche et prend un quart de singe\n", joueur->numero);
		fin_de_la_manche(partie, joueur);
	}
	else if (input == '?') {
		interroge(partie, joueur);
	}
	else {
		ajouter_lettre(&partie->mot, input);
		if (mot_existe(&partie->mot)) {
			printf("le mot %s existe et le joueur %d prend un quart de singe\n", partie->mot.lettres, joueur->numero);
			fin_de_la_manche(partie, joueur);
		}
	}
}


void test_joueur() {
	printf("Test joueur reussi\n");
}
