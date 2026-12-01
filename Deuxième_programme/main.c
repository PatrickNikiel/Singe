#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "dictionnaire.h"

void test_joueur() {
    Mot mot;

    init_mot(&mot);

    assert(mot.longueur == 0);
    assert(mot.lettres[0] == '\0');

    ajouter_lettre(&mot, 'a');

    assert(mot.longueur == 1);
    assert(strcmp(mot.lettres, "a") == 0);

    ajouter_lettre(&mot, 'b');

    assert(mot.longueur == 2);
    assert(strcmp(mot.lettres, "ab") == 0);

    assert(mot.lettres[2] == '\0');

    supprimer_mot(&mot);
}

int main() {
    test_joueur();
    printf("Tous les tests sont passes !");
    return 0;
}