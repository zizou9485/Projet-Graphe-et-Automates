//
// Created by Bryan on 23/11/2025.
//
#include <stdio.h>
#include "graphe.h"

void allouerGraphe(Graphe *g, int n) {
    g->n = n;
    g->L = (long long **)malloc(n * sizeof(long long *));
    g->P = (int **)malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++) {
        g->L[i] = (long long *)malloc(n * sizeof(long long));
        g->P[i] = (int *)malloc(n * sizeof(int));
    }
}

void libererGraphe(Graphe *g) {
    for (int i = 0; i < g->n; i++) {
        free(g->L[i]);
        free(g->P[i]);
    }
    free(g->L);
    free(g->P);
}

void afficherMatrice(Graphe *g, char type, char *titre) {
    printf("\n--- %s ---\n", titre);
    printf("      ");
    for(int i=0; i < g->n; i++) printf("%4d ", i); // Titres colonnes
    printf("\n");
    printf("     +");
    for(int i=0; i < g->n; i++) printf("-----");
    printf("\n");

    for (int i = 0; i < g->n; i++) {
        printf("%4d |", i); // Titres lignes
        for (int j = 0; j < g->n; j++) {
            if (type == 'L') {
                if (g->L[i][j] >= INF)
                    printf(" INF ");
                else
                    printf("%4lld ", g->L[i][j]);
            } else { // Matrice P
                printf("%4d ", g->P[i][j]);
            }
        }
        printf("\n");
    }
}

int chargerGraphe(Graphe *g, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "r");
    if (!f) {
        printf("Erreur : Impossible d'ouvrir le fichier %s\n", nomFichier);
        return 0;
    }

    int n, m;
    // Lecture ligne 1 : Nombre de sommets
    fscanf(f, "%d", &n);
    allouerGraphe(g, n);

    // Initialisation par défaut (Diagonale à 0, le reste à INF, P à i)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) g->L[i][j] = 0;
            else g->L[i][j] = INF;
            g->P[i][j] = i; // Initialisation par défaut des prédécesseurs
        }
    }

    // Lecture ligne 2 : Nombre d'arcs
    fscanf(f, "%d", &m);

    // Lecture des arcs : Origine, Destination, Poids
    int u, v;
    long long w;
    for (int i = 0; i < m; i++) {
        if (fscanf(f, "%d %d %lld", &u, &v, &w) == 3) {
            // Vérification des bornes
            if (u >= 0 && u < n && v >= 0 && v < n) {
                g->L[u][v] = w;
                // Note : P est déjà initialisé à 'u' (ligne i) par défaut
            }
        }
    }

    fclose(f);
    return 1;
}

int floydWarshall(Graphe *g) {
    int n = g->n;

    // Affichage initial
    printf("\n=== ETAT INITIAL ===\n");
    afficherMatrice(g, 'L', "Matrice des Distances (L0)");
    afficherMatrice(g, 'P', "Matrice des Predecesseurs (P0)");

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // Règle de l'infini pour éviter les calculs inutiles
                if (g->L[i][k] != INF && g->L[k][j] != INF) {
                    if (g->L[i][k] + g->L[k][j] < g->L[i][j]) {
                        g->L[i][j] = g->L[i][k] + g->L[k][j];
                        g->P[i][j] = g->P[k][j]; // Mise à jour du prédécesseur
                    }
                }
            }
        }
        // Affichage intermédiaire
        printf("\n=== APRES ITERATION k = %d (Pivot %d) ===\n", k+1, k);
        afficherMatrice(g, 'L', "Matrice L");
        afficherMatrice(g, 'P', "Matrice P");
    }

    // Détection des circuits absorbants
    for (int i = 0; i < n; i++) {
        if (g->L[i][i] < 0) return 1; // Circuit absorbant trouvé
    }
    return 0;
}

void afficherChemin(Graphe *g, int depart, int arrivee) {
    // Cas où il n'y a pas de chemin
    if (g->L[depart][arrivee] == INF) {
        printf("   Chemin %d -> %d : PAS DE CHEMIN (Infini)\n", depart, arrivee);
        return;
    }

    // Cas où départ = arrivée
    if (depart == arrivee) {
        printf("   Chemin %d -> %d : Cout 0 (Sur place)\n", depart, arrivee);
        return;
    }

    printf("   Chemin %d -> %d (Cout : %lld) : ", depart, arrivee, g->L[depart][arrivee]);

    // Reconstruction du chemin à l'envers
    int chemin[1000];
    int taille = 0;
    int curr = arrivee;

    // On remonte via la matrice P tant qu'on n'est pas au départ
    while (curr != depart) {
        chemin[taille++] = curr;
        curr = g->P[depart][curr];

        // Sécurité anti-boucle infinie (si circuit absorbant non détecté par erreur)
        if (taille > g->n + 2) break;
    }
    chemin[taille++] = depart;

    // Affichage dans le bon ordre (on dépile)
    for (int i = taille - 1; i >= 0; i--) {
        printf("%d", chemin[i]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

