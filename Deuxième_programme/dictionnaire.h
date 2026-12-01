#pragma once

#include<stdio.h>
#include <stdlib.h>

typedef struct {
	char* lettres;
	int longueur;
	int capacite;
} Mot;

void init_mot(Mot* mot);

void ajouter_lettre(Mot* mot, char lettre);

void supprimer_mot(Mot* mot);

int fait_partie_dictionnaire(Mot* mot);

int fait_partie_mot_dictionnaire(Mot* mot);
