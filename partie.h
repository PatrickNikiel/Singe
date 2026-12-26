#pragma once

#include "dictionnaire.h"
typedef struct Joueur Joueur;

//Etats de la partie
enum Etats { PARTIE_ON = 1, PARTIE_OFF = 0 };

typedef struct Partie {
	int state;
	int tour;
	int nbJoueurs;
	Joueur** joueurs;
	char* ordre;
	Dictionnaire* dic;
} Partie;

/**
 * @brief Commence la partie
 * @param[in,out] partie Partie dans laquelle se passe le jeu
 * @param[in] ordre Ordre des joueurs et des robots dans lequels ils vont jouer
 * @param[in] ordre Dictionnaire utilisée pour le lancement de la partie
 */
void init_partie(Partie* partie, char* ordre, Dictionnaire* dic);

/**
 * @brief Avance d'un tour la partie, donne la main au prochain joueur/robot
 * @param[in,out] partie Partie dans laquelle se passe le jeu
 * @param[in] action_forcee Execute l'action a la place du prochain joueur si elle n'est pas egale a un espace
 */
void prochain_tour(Partie* partie, const char action_forcee);
/**
 * @brief Supprime la partie et libère sa place mémoire
 * @param[out] mot Partie à supprimer
 * @sa init_partie(Partie* partie)
 */
void free_partie(Partie* partie);

/**
 * @brief Termine la manche
 * @param[in,out] partie Partie dont on termine une manche
 * @param[in,out] joueur Joueur qui a perdu la manche
 * @sa free_partie(Partie* partie)
 * @sa prochain_tour(Partie* partie)
 */
void fin_de_la_manche(Partie* partie, Joueur* joueur);

/**
 * @brief Test les fonctions du composant Partie
 */
void test_partie();
