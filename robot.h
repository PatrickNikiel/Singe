/**
 * @file robot.h
 * @brief Composant robot
*/

#include "partie.h"
#include "dictionnaire.h"
#pragma once

/**
 * @brief Utilisateur robot qui joue automatiquement
*/
typedef struct {
	int nbBluff; ///< Nombre de bluff faits
	int bluffReussis; ///< Nombre de bluff reussis
	int nbDemandes; ///< Nombre d'interrogation du joueur precedent
	int demandesReussies; ///< Nombre de d'interrogations reussies
} Robot;


/**
 * @brief Initialise un robot
 * @param[out] rob Robot qui va être initialisé
*/
void init_robot(Robot* rob);
/**
 * @brief Prend une decision considérée risquée selon des statistiques si la fonction retourne vraie
 * @param[in] reussis Nombre de fois que cette décision à été réussie précedement
 * @param[in] total Nombre de fois que cette décision à été prise précedement
 * @param[in] tour Tour actuel de la partie
 * @return 1 si la decision risquée doit être prise, 0 si non
 */
int decision(int reussis, int total, int tour);

/**
 * @brief Retourne vrai si le robot doit bluffer
 * @param[in] robot Robot qui souhaite bluffer
 * @param[in] tour Tour actuel de la partie
 * @return 1 si le robot doit bluffer, 0 si le robot ne doit pas bluffer
*/
int doit_bluffer(Robot *robot, int tour);

/**
 * @brief Retourne un prochain caractère de mot plus ou moins crédible
 * @param[in, out] rob Robot qui va bluffer
 * @param[in] dic Dictionnaire
 * @param[in] precedent Lettre précédemment saisie
 * @return Caractère que le robot utilisera pour bluffer
*/
char bluff(Robot *rob, Dictionnaire* dic, char precedent);

/**
 * @brief Retourne un mot aléatoire commencent par une suite de lettres
 * @param[in] mot_depart Lettres qui vont commencer le mot retourné
 * @param[in] resultat 
 * @return Le mot aléatoire trouvé
*/
void devine(const Mot* mot_depart, Mot* resultat);

/**
 * @brief Retourne vrai si le robot doit questionner le joueur précédent
 * @param[in, out] robot Robot qui souhaite questionner
 * @param[in] tour Tour actuel de la partie
 * @return 1 si le robot doit questionner, 0 si le robot ne doit pas questionner
*/
int doit_demander(Robot* robot, int tour);

/**
 * @brief Retourne un caractère qui complete ou continue un mot aléatoire du dictionnaire, le robot abandonne si il ne trouve pas de mot dans le dictionnaire qui commence par le paramètre mot.
 * @param[in, out] rob Robot qui souhaite completer le mot
 * @param[in] mot Mot qui sert de base a compléter
 * @return Le caractère completant le mot, '!' si aucun mot
*/
char complete(Robot* rob, char* mot);

/**
 * @brief Detruit un robot
 * @param[in, out] robot Robot à détruire
*/
void free_robot(Robot* robot);

/**
 * @brief Teste le composant robot
*/
void test_robot();
