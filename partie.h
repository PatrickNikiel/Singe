/**
 * @file partie.h
 * @brief Composant partie
*/

#pragma once
#include "dictionnaire.h"
#include "mot.h"


/**
 * @brief Joueur de la partie
*/
typedef struct Joueur Joueur;

/**
 * @brief Etats de la partie
*/
enum Etats {
	PARTIE_ON = 1, ///< Partie en cours
	PARTIE_OFF = 0 ///< Partie finie
};

/**
 * @brief Partie en cours
*/
typedef struct Partie {
	int state; ///< Etat dans lequel est la partie
	int tour; ///< N° du tour de la partie
	int nbJoueurs; ///< Nombre de joueurs dans la partie
	Joueur** joueurs; ///< Liste de joueurs
	char* ordre; ///< Ordre des joueurs
	Dictionnaire* dic; ///< Dictionnaire de la partie
	Mot mot; ///< Mot d'une manche
} Partie;

/**
 * @brief Commence la partie
 * @param[in,out] partie Partie dans laquelle se passe le jeu
 * @param[in] ordre Ordre des joueurs et des robots dans lequels ils vont jouer
 * @param[in] dic Dictionnaire utilisée pour le lancement de la partie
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
 * @param[out] partie Partie à supprimer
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
