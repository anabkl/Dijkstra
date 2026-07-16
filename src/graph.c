#include <stdio.h>
#include <string.h>
#include "graph.h"

void initGraph(Graph *graph) {
    int i, j;

    graph->count = 0;

    for (i = 0; i < MAX_NODES; i++) {
        for (j = 0; j < MAX_NODES; j++) {
            graph->distance[i][j] = (i == j) ? 0 : INF;
        }
    }
}

void addPlace(Graph *graph, const char *name) {
    if (graph->count >= MAX_NODES) {
        return;
    }

    strncpy(graph->names[graph->count], name, sizeof(graph->names[graph->count]) - 1);
    graph->names[graph->count][sizeof(graph->names[graph->count]) - 1] = '\0';
    graph->count++;
}

void addRoad(Graph *graph, int from, int to, int distance) {
    if (from < 0 || to < 0 || from >= graph->count || to >= graph->count || distance <= 0) {
        return;
    }

    graph->distance[from][to] = distance;
    graph->distance[to][from] = distance;
}

void loadCampusMap(Graph *graph) {
    initGraph(graph);

    addPlace(graph, "Entree principale");
    addPlace(graph, "Administration");
    addPlace(graph, "Bibliotheque");
    addPlace(graph, "Amphi A");
    addPlace(graph, "Bloc Informatique");
    addPlace(graph, "Laboratoire IA");
    addPlace(graph, "Cafeteria");
    addPlace(graph, "Parking");
    addPlace(graph, "Terrain sport");

    addRoad(graph, 0, 1, 4);
    addRoad(graph, 0, 7, 3);
    addRoad(graph, 1, 2, 5);
    addRoad(graph, 1, 3, 6);
    addRoad(graph, 2, 4, 4);
    addRoad(graph, 2, 6, 7);
    addRoad(graph, 3, 4, 3);
    addRoad(graph, 4, 5, 2);
    addRoad(graph, 4, 6, 4);
    addRoad(graph, 5, 8, 6);
    addRoad(graph, 6, 8, 5);
    addRoad(graph, 7, 1, 2);
    addRoad(graph, 7, 6, 9);
}

void printPlaces(const Graph *graph) {
    int i;

    printf("\nListe des lieux:\n");
    for (i = 0; i < graph->count; i++) {
        printf("  %2d. %s\n", i, graph->names[i]);
    }
}

void printRoads(const Graph *graph) {
    int i, j;

    printf("\nConnexions du campus:\n");
    for (i = 0; i < graph->count; i++) {
        for (j = i + 1; j < graph->count; j++) {
            if (graph->distance[i][j] != INF) {
                printf("  %-20s <-> %-20s : %d min\n",
                       graph->names[i], graph->names[j], graph->distance[i][j]);
            }
        }
    }
}

static int findNearestUnvisited(const Graph *graph, const int visited[], const int distance[]) {
    int i;
    int bestIndex = -1;
    int bestDistance = INF;

    for (i = 0; i < graph->count; i++) {
        if (!visited[i] && distance[i] < bestDistance) {
            bestDistance = distance[i];
            bestIndex = i;
        }
    }

    return bestIndex;
}

void dijkstra(const Graph *graph, int start, ShortestPathResult *result) {
    int visited[MAX_NODES] = {0};
    int i, step;

    for (i = 0; i < graph->count; i++) {
        result->distance[i] = INF;
        result->previous[i] = -1;
    }

    result->distance[start] = 0;

    for (step = 0; step < graph->count; step++) {
        int current = findNearestUnvisited(graph, visited, result->distance);

        if (current == -1) {
            break;
        }

        visited[current] = 1;

        for (i = 0; i < graph->count; i++) {
            int road = graph->distance[current][i];

            if (!visited[i] && road != INF) {
                int newDistance = result->distance[current] + road;

                if (newDistance < result->distance[i]) {
                    result->distance[i] = newDistance;
                    result->previous[i] = current;
                }
            }
        }
    }
}

void printShortestPath(const Graph *graph, const ShortestPathResult *result, int start, int end) {
    int path[MAX_NODES];
    int size = 0;
    int current = end;
    int i;

    if (result->distance[end] == INF) {
        printf("\nAucun chemin trouve entre %s et %s.\n", graph->names[start], graph->names[end]);
        return;
    }

    while (current != -1) {
        path[size++] = current;
        current = result->previous[current];
    }

    printf("\nChemin le plus court:\n  ");
    for (i = size - 1; i >= 0; i--) {
        printf("%s", graph->names[path[i]]);
        if (i > 0) {
            printf(" -> ");
        }
    }

    printf("\n\nDetails du trajet:\n");
    for (i = size - 1; i > 0; i--) {
        int from = path[i];
        int to = path[i - 1];

        printf("  %-20s -> %-20s : %d min\n",
               graph->names[from], graph->names[to], graph->distance[from][to]);
    }

    printf("\nDistance totale: %d minutes\n", result->distance[end]);
}
