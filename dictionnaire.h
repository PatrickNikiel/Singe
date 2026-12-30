/**
 * @file dictionnaire.h
 * @brief Composant dictionnaire, mot et probabilites
*/


#pragma once
/**
 * @brief Chemin vers le fichier du dictionnaire
*/
extern const char* const CHEMIN_DICTIONNAIRE;

#include<stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Constantes
*/
enum{
	MAX_LETTRES=26 ///< Nombre de lettres dans l'alphabet
};

/**
 * @brief Represente le nombre de fois qu'une lettre suive une autre
*/
typedef struct {
	char precedent; ///< Lettre precedente
	char prochain; ///< Lettre suivant la precedente
	int occurences; ///< Le nombre de fois
} Probabilite;

/**
 * @brief Contient les statistiques du dictionnaire
*/
typedef struct {
	Probabilite* probas; ///< Probabilites du dictionnaire
	int totalProbas; ///< Nombre de probabilite
	int longueurMax; ///< Taille du mot le plus grand
} Dictionnaire;

/**
 * @brief Contient les sinformations concernant un mot
*/
typedef struct {
	char* lettres; ///<Les lettres du mot
	int longueur; ///<La longueur du mot
	int capacite; ///<L'espace mémoire alloué dynamiquement
} Mot;

/**
 * @brief Initialise un mot
 * @param[out] mot Mot à initaliser
 */
void init_mot(Mot* mot);

/**
 * @brief Ajoute une lettre à un mot
 * @param[in,out] mot Mot dans lequel on ajoute un lettre
 * @param[in] lettre Lettre à ajouter
 */
void ajouter_lettre(Mot* mot, char lettre);

/**
 * @brief Supprime un mot et libère sa place mémoire
 * @param[out] mot Mot à supprimer
 * @sa init_mot(Mot* mot)
 */
void free_mot(Mot* mot);

/**
 * @brief Vérifie si un mot existe dans le dictionnaire
 * @param[in] mot Mot à vérifier
 * @return Booléen indiquant si le mot existe dans le dictionnaire
 */
int mot_existe(Mot* mot);

/**
 * @brief Vérifie si une chaine de caractère est le début d'un mot
 * @param[in] mot Mot auquel doivent appartenir les lettres
 * @param[in] lettres Lettres à vérifier
 * @return Booléen indiquant si les lettres existent dans le dictionnaire
 */
int lettres_existent(Mot* mot,Mot* lettres);

/**
 * @brief Laisse l'utilisateur saisir un mot
 * @param[in,out] mot Mot qui sera rempli par l'utilisateur
 */
void saisir_mot(Mot* mot);

void init_dictionnaire(Dictionnaire* dic);

char* lettres_suivante(char* mot);

/**
 * @brief Teste le composant dictionnaire
 */
void test_dictionnaire();
