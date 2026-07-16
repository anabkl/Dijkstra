#include <stdio.h>
#include "graph.h"

#define RESET "\033[0m"
#define GREEN "\033[32m"
#define CYAN "\033[36m"
#define YELLOW "\033[33m"
#define BOLD "\033[1m"

static void printHeader(void) {
    printf(CYAN "\n");
    printf("============================================================\n");
    printf("              CampusPath - Dijkstra en C\n");
    printf("============================================================\n" RESET);
    printf("Mini-projet Structure de Donnees: graphes et plus court chemin\n");
}

static void printMenu(void) {
    printf(BOLD "\nMenu\n" RESET);
    printf("  1. Afficher les lieux du campus\n");
    printf("  2. Afficher les connexions\n");
    printf("  3. Chercher le plus court chemin\n");
    printf("  4. Comprendre rapidement Dijkstra\n");
    printf("  0. Quitter\n");
    printf(YELLOW "Votre choix: " RESET);
}

static int readIndex(const Graph *graph, const char *label) {
    int value;

    printPlaces(graph);
    printf(YELLOW "\n%s [0-%d]: " RESET, label, graph->count - 1);
    if (scanf("%d", &value) != 1) {
        while (getchar() != '\n') {
        }
        return -1;
    }

    if (value < 0 || value >= graph->count) {
        return -1;
    }

    return value;
}

static void showSimpleExplanation(void) {
    printf("\nDijkstra b tariqa simple:\n");
    printf("  1. On commence par un lieu de depart, sa distance = 0.\n");
    printf("  2. Les autres lieux prennent une distance tres grande.\n");
    printf("  3. A chaque tour, on choisit le lieu non visite le plus proche.\n");
    printf("  4. On teste ses voisins: si un chemin est plus court, on met a jour.\n");
    printf("  5. Le tableau previous garde par ou on est passe pour reconstruire le chemin.\n");
}

static void runShortestPath(const Graph *graph) {
    ShortestPathResult result;
    int start = readIndex(graph, "Point de depart");
    int end;

    if (start == -1) {
        printf("\nChoix invalide.\n");
        return;
    }

    end = readIndex(graph, "Destination");
    if (end == -1) {
        printf("\nChoix invalide.\n");
        return;
    }

    dijkstra(graph, start, &result);
    printShortestPath(graph, &result, start, end);
}

int main(void) {
    Graph campus;
    int choice = -1;

    loadCampusMap(&campus);
    printHeader();

    while (choice != 0) {
        printMenu();

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n') {
            }
            printf("\nVeuillez entrer un nombre.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printPlaces(&campus);
                break;
            case 2:
                printRoads(&campus);
                break;
            case 3:
                runShortestPath(&campus);
                break;
            case 4:
                showSimpleExplanation();
                break;
            case 0:
                printf(GREEN "\nProjet termine. Merci d'avoir utilise CampusPath.\n" RESET);
                break;
            default:
                printf("\nChoix invalide.\n");
        }
    }

    return 0;
}
