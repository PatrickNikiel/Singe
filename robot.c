#include "robot.h"
#include "dictionnaire.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>

Robot init_robot() {
	Robot rob;
	rob.nbBluff = 0;
	rob.bluffReussis = 0;
	return rob;
}

int doit_bluffer(Robot *robot, int tour) {
	if (robot->nbBluff > 0) {
		float taux = (float) robot->bluffReussis/robot->nbBluff;
		taux = pow(sqrt(taux), sqrt(tour));
		if (taux > 0.5f) {
			return 1;
		}
	}
	return 0;
}

char bluff(Robot *rob, Dictionnaire* dic) {
	char precedent = 'A'-'A';
	int total = 0;
	for (int i=0; i<MAX_LETTRES; i++) {
		total += dic->probas[precedent*MAX_LETTRES+i].occurences;
	}
	int random = (rand() + (rand()<<16)) % total;
	//printf("%d %d", random, total);
	int r=0;
	while (total > random) {
		total -= dic->probas[precedent*MAX_LETTRES+r].occurences;
		++r;
	}
	return r+'A';
}

int doit_demander(Robot* robot) {
	return 1;
}

void test_robot() {
	Robot robot = init_robot();
	assert(robot.bluffReussis == 0);
	assert(robot.nbBluff == 0);
	assert(doit_bluffer(&robot, 0)==0);

	Dictionnaire dic;
	init_dictionnaire(&dic);

	char choice = bluff(&robot, &dic);
	assert(choice >= 'A' && choice <= 'Z');
}
