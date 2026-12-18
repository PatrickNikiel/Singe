#include <stdio.h>

#include "dictionnaire.h"
#include "partie.h"
#include "joueur.h"

void tests() {
	test_partie();
	test_dictionnaire();
	test_joueur();
	printf("Tous les tests sont passes !\n");
}

int main(int argc, char* argv[]) {
	tests();
	Partie partie;
	if (argc == 2) {
		init_partie(&partie, argv[1]);
	}
	else {
		printf("Executez le programme avec un argument");
		exit(1);
	}
	return 0;
}
