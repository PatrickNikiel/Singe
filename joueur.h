#pragma once
#include "dictionnaire.h"

typedef struct Partie Partie;

typedef struct Joueur {
	int quarts;
	int numero;
	int humain;
	Mot mot;
} Joueur;

/**
* @brief Créer une structure joueur
* @param[in, out] joueur Structure Joueur definie plus tôt
* @param[in] est_humain Si est égal à 1, humain, si non c'est un robot
* @param[in] numero Position dans l'ordre des tour
* @sa free_joueur(Joueur* joueur)
*/
void init_joueur(Joueur* joueur, int est_humain, int numero);

/**
* @brief Permet au joueur actuel de choisir une action
* @param[in,out] joueur Joueur dont c'est le tour
* @param[in,out] partie Partie dans laquelle se déroule ce tour
* @sa prochain_tour(Partie* partie)
* @sa fin_de_la_manche(Partie* partie, Joueur* joueur)
* @sa ajouter_lettre(Mot* mot, char lettre)
* @sa mot_existe(Mot* mot)
* @sa lettres_existent(Mot* mot)
*/
void joue(Joueur* joueur, Partie* partie);

/**
 * @brief Supprime une structure joueur
* @param[in,out] joueur Joueur qui sera supprimer
*/
void free_joueur(Joueur* joueur);

/**
 * @brief Teste le composant Joueur
*/
void test_joueur();
