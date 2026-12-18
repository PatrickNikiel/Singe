#pragma once
#include "dictionnaire.h"

typedef struct Partie Partie;

typedef struct Joueur {
	int quarts;
	int numero;
	int humain;
	Mot mot;
} Joueur;

void init_joueur(Joueur* joueur, int est_humain, int numero);

/**
* brief Permet au joueur actuel de choisir une action
* @param[in,out] joueur Joueur dont c'est le tour
* @param[in,out] partie Partie dans laquelle se déroule ce tour
* @sa prochain_tour(Partie* partie)
* @sa fin_de_la_manche(Partie* partie, Joueur* joueur)
* @sa ajouter_lettre(Mot* mot, char lettre)
* @sa mot_existe(Mot* mot)
* @sa lettres_existent(Mot* mot)
*/
void joue(Joueur* joueur, Partie* partie);

void free_joueur(Joueur* joueur);
