#include "partie.h"
#pragma once

typedef struct {
	int nbBluff;
	int bluffReussis;
	int nbDemandes;
	int demandesReussies;
} Robot;

Robot init_robot();

int doit_bluffer(Robot *robot, int tour);

int doit_demander(Robot* robot);

void free_robot(Robot* robot);

void test_robot();
