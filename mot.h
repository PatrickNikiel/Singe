#pragma once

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
 * @brief Vérifie si un mot existe dans le dictionnaire
 * @param[in] mot Mot à vérifier
 * @return Booléen indiquant si le mot existe dans le dictionnaire
 */
int mot_existe(Mot* mot);

/**
 * @brief Change le mot par une suite de caractères
 * @param[out] mot Mot dans lequel vont être écris les caractères
 * @param[in] lettres Lettres qui vont êtres insérées dans le mot
*/
void mettre_mot(Mot* mot, char* lettres);

/**
 * @brief Teste le composant mot
*/
void test_mot();

/**
 * @brief Supprime un mot et libère sa place mémoire
 * @param[out] mot Mot à supprimer
 * @sa init_mot(Mot* mot)
 */
void free_mot(Mot* mot);

