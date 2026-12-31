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
 * @brief Supprime un mot et libère sa place mémoire
 * @param[out] mot Mot à supprimer
 * @sa init_mot(Mot* mot)
 */
void free_mot(Mot* mot);

