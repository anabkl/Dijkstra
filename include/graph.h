#ifndef GRAPH_H
#define GRAPH_H

#define MAX_NODES 12
#define INF 1000000

typedef struct {
    int count;
    char names[MAX_NODES][40];
    int distance[MAX_NODES][MAX_NODES];
} Graph;

typedef struct {
    int distance[MAX_NODES];
    int previous[MAX_NODES];
} ShortestPathResult;

void initGraph(Graph *graph);
void addPlace(Graph *graph, const char *name);
void addRoad(Graph *graph, int from, int to, int distance);
void loadCampusMap(Graph *graph);
void printPlaces(const Graph *graph);
void printRoads(const Graph *graph);
void dijkstra(const Graph *graph, int start, ShortestPathResult *result);
void printShortestPath(const Graph *graph, const ShortestPathResult *result, int start, int end);

#endif
