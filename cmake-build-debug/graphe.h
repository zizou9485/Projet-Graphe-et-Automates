//
// Created by Bryan on 23/11/2025.
//

#ifndef UNTITLED2_GRAPHE_H
#define UNTITLED2_GRAPHE_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define INF (LLONG_MAX / 2)

// Structure représentant le graphe
typedef struct {
    int n;          // Nombre de sommets
    long long **L;  // Matrice des distances (Longueurs)
    int **P;        // Matrice des prédécesseurs
} Graphe;

void allouerGraphe(Graphe *g, int n);

void libererGraphe(Graphe *g);

void afficherMatrice(Graphe *g, char type, char *titre);

int chargerGraphe(Graphe *g, const char *nomFichier);

int floydWarshall(Graphe *g);

void afficherChemin(Graphe *g, int depart, int arrivee);

#endif //UNTITLED2_GRAPHE_H