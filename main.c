#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "dictionnaire.h"

void test_dictionnaire() {
    Mot mot;

    init_mot(&mot);

    assert(mot.longueur == 0);
    assert(mot.lettres[0] == '\0');

    ajouter_lettre(&mot, 'a');

    assert(mot.longueur == 1);
    assert(strcmp(mot.lettres, "A") == 0);

    ajouter_lettre(&mot, 'b');

    assert(mot.longueur == 2);
    assert(strcmp(mot.lettres, "AB") == 0);

    assert(mot.lettres[2] == '\0');

    ajouter_lettre(&mot, 'a');
    ajouter_lettre(&mot, 'c');

    assert(!mot_existe(&mot));
    assert(lettres_existent(&mot));

    ajouter_lettre(&mot, 'a');

    assert(strcmp(mot.lettres, "ABACA") == 0);
    assert(mot_existe(&mot));

    ajouter_lettre(&mot, 'a');

    assert(!mot_existe(&mot));
    assert(!lettres_existent(&mot));

    supprimer_mot(&mot);

}

int main() {
    test_dictionnaire();
    printf("Tous les tests sont passes !");
	printf("\n");
	printf("test10\n");
	printf("test10\n");
    return 0;
}
