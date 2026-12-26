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
*/
void init_robot(Robot* rob);

int decision(int reussis, int total, int tour);

int doit_bluffer(Robot *robot, int tour);

char bluff(Robot *rob, Dictionnaire* dic, char precedent);

int doit_demander(Robot* robot, int tour);

char complete(Robot* rob, char* mot);

/**
 * @brief Detruit un robot
*/
void free_robot(Robot* robot);

void test_robot();
