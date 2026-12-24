#include "robot.h"
#include "dictionnaire.h"
#include <assert.h>
#include <math.h>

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

char bluff(Robot *rob, Partie* partie, Dictionnaire* dic) {
	char r = 'A';
	return 'A';
}

int doit_demander(Robot* robot) {
	return 1;
}

void test_robot() {
	Robot robot = init_robot();
	assert(robot.bluffReussis == 0);
	assert(robot.nbBluff == 0);
	assert(doit_bluffer(&robot, 0)==0);

	printf("Test robot reussi\n");
}
