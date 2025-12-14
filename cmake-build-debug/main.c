#include <stdio.h>
#include "graphe.h"


int main() {
    // Liste complète des 13 graphes
    const char *nomsFichiers[] = {
        "graphe1.txt", "graphe2.txt", "graphe3.txt", "graphe4.txt",
        "graphe5.txt", "graphe6.txt", "graphe7.txt", "graphe8.txt",
        "graphe9.txt", "graphe10.txt", "graphe11.txt", "graphe12.txt", "graphe13.txt"
    };
    int nbGraphes = 13;

    int mode;
    printf("=== MENU ===\n");
    printf("1. Mode Interactif (Un seul graphe)\n");
    printf("2. Mode Validation (Traces pour les 13 graphes)\n");
    printf("Votre choix : ");
    scanf("%d", &mode);

    if (mode == 2) {
        printf("\nGeneration du fichier 'traces_execution.txt' en cours...\n");

        // Redirection de la sortie standard vers le fichier traces_execution.txt
        FILE *fichierTrace = freopen("traces_execution.txt", "w", stdout);

        if (!fichierTrace) {
            fprintf(stderr, "Erreur de creation du fichier traces.\n");
            return 1;
        }

        printf("=== TRACES D'EXECUTION - PROJET FLOYD-WARSHALL ===\n\n");

        for (int k = 0; k < nbGraphes; k++) {
            Graphe g;
            printf("#######################################################\n");
            printf("### TRAITEMENT DU FICHIER : %s\n", nomsFichiers[k]);
            printf("#######################################################\n");

            if (chargerGraphe(&g, nomsFichiers[k])) {
                // Exécution de l'algorithme (les matrices intermédiaires s'affichent)
                int absorbant = floydWarshall(&g);

                if (absorbant) {
                    printf("\n/!\\ RESULTAT : CIRCUIT ABSORBANT DETECTE.\n");
                    printf("Impossible de lister les plus courts chemins (non définis).\n");
                }
                else {
                    printf("\nRESULTAT : Pas de circuit absorbant.\n");

                    // --- NOUVEAU : LISTING DE TOUS LES CHEMINS ---
                    printf("\n--- LISTE COMPLETE DES PLUS COURTS CHEMINS ---\n");
                    for (int i = 0; i < g.n; i++) {
                        for (int j = 0; j < g.n; j++) {
                            // On affiche tous les chemins, sauf d'un point vers lui-même
                            if (i != j) {
                                afficherChemin(&g, i, j);
                            }
                        }
                    }
                    printf("----------------------------------------------\n");
                }

                libererGraphe(&g);
            } else {
                printf("ERREUR : Impossible d'ouvrir %s\n", nomsFichiers[k]);
            }
            printf("\n\n");
        }

        fclose(fichierTrace);
        // On ne peut plus afficher ici car stdout est fermé
    }
    else {
        // --- MODE INTERACTIF  ---
        char nomFichier[100];
        int choix = 1;
        while (choix) {
            Graphe g;
            printf("\nFichier : ");
            scanf("%s", nomFichier);
            if (chargerGraphe(&g, nomFichier)) {
                int abs = floydWarshall(&g);
                if (!abs) {
                    // Boucle de demande utilisateur...
                    int d, a; char rep;
                    do {
                        printf("\nSouhaitez-vous connaitre un chemin ? (o/n) : "); scanf(" %c", &rep);
                        if (rep == 'o') {
                            printf("Sommet de depart ? ");
                            scanf("%d", &d);
                            printf("Sommet d'arrivee ? ");
                            scanf("%d", &a);
                            if (d>=0 && d<g.n && a>=0 && a<g.n) afficherChemin(&g, d, a);
                        }
                    } while(rep=='o');
                } else {
                     printf("Circuit absorbant !\n");
                }
                libererGraphe(&g);
            }
            printf("\nVoulez-vous traiter un autre graphe ? (1: Oui/0: Non) : "); scanf("%d", &choix);
        }
    }

    return 0;
}