/**
 * @file joueur.h
 * @brief Composant joueur
*/

#pragma once
#include "dictionnaire.h"
#include "robot.h"

/**
 * @brief Partie du jeu
*/
typedef struct Partie Partie;

/**
 * @brief Représente un joueur
 */
typedef struct Joueur {
	int quarts; ///< Quarts de singe
	int numero; ///< Numero du joueur
	int humain; ///< Est humain si est égal à 1, si non c'est un robot
	Robot robot; ///< Information du robot si il n'est pas humain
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
 * @param[in,out] action_forcee Execute l'action a la place du joueur si non egale a un espace
 * @sa prochain_tour(Partie* partie)
 * @sa fin_de_la_manche(Partie* partie, Joueur* joueur)
 * @sa ajouter_lettre(Mot* mot, char lettre)
 * @sa mot_existe(Mot* mot)
 * @sa lettres_existent(Mot* mot)
 */
void joue(Joueur* joueur, Partie* partie, char action_forcee);

/**
 * @brief Supprime une structure joueur
 * @param[in,out] joueur Joueur qui sera supprimer
 */
void free_joueur(Joueur* joueur);

/**
 * @brief Teste le composant Joueur
 */
void test_joueur();
