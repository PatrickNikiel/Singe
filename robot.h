#include "partie.h"
#include "dictionnaire.h"
#pragma once

typedef struct {
	int nbBluff;
	int bluffReussis;
	int nbDemandes;
	int demandesReussies;
} Robot;

void init_robot(Robot* rob);

int decision(int reussis, int total, int tour);

int doit_bluffer(Robot *robot, int tour);

char bluff(Robot *rob, Dictionnaire* dic, char precedent);

int doit_demander(Robot* robot, int tour);

char complete(Robot* rob, char* mot);

void free_robot(Robot* robot);

void test_robot();
