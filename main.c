#include <stdio.h>
#include <stdlib.h>

#include "dictionnaire.h"
#include "partie.h"
#include "joueur.h"
#include "robot.h"
#include <time.h>

void tests() {
	test_dictionnaire();
	test_joueur();
	test_robot();
	test_partie();
	printf("Tous les tests sont passes !\n");
}

int main(int argc, char* argv[]) {
	srand(time(NULL));
	tests();

	Partie partie;
	if (argc == 2) {
		init_partie(&partie, argv[1]);
		while (partie.state != PARTIE_OFF) {
			prochain_tour(&partie, ' ');
		}
	}
	else {
		printf("Executez le programme avec un argument");
		exit(1);
	}
	return 0;
}
