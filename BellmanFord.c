#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_VERTICES 100
#define INF INT_MAX

struct Edge {
    int src, dest, weight;
};

struct Graph {
    int V; 
    int E; 
    struct Edge* edge;
};

struct Graph* createGraph(int V, int E) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->V = V;
    graph->E = E;
    graph->edge = (struct Edge*)malloc(E * sizeof(struct Edge));
    return graph;
}

void printArr(int dist[], int V) {
    printf("Vertex \t Distance from Source\n");
    for (int i = 0; i < V; ++i)
        printf("%d \t %d\n", i, dist[i]);
}

bool bellmanFord(struct Graph* graph, int src) {
    int V = graph->V;
    int E = graph->E;
    int dist[V];

    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[src] = 0;

    for (int i = 1; i <= V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = graph->edge[j].src;
            int v = graph->edge[j].dest;
            int weight = graph->edge[j].weight;
            
            if (dist[u] != INF && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
            }
        }
    }

    for (int j = 0; j < E; j++) {
        int u = graph->edge[j].src;
        int v = graph->edge[j].dest;
        int weight = graph->edge[j].weight;
        
        if (dist[u] != INF && dist[u] + weight < dist[v]) {
            printf("\nGraph contains a negative weight cycle!\n");
            return false; 
        }
    }

    printf("\nBellman-Ford Algorithm Results\n");
    printArr(dist, V);

    return true; 
}

int main() {
    int V = 5; 
    int E = 8; 
    struct Graph* graph = createGraph(V, E);

    graph->edge[0].src = 0; graph->edge[0].dest = 1; graph->edge[0].weight = -1;
    graph->edge[1].src = 0; graph->edge[1].dest = 2; graph->edge[1].weight = 4;
    graph->edge[2].src = 1; graph->edge[2].dest = 2; graph->edge[2].weight = 3;
    graph->edge[3].src = 1; graph->edge[3].dest = 3; graph->edge[3].weight = 2;
    graph->edge[4].src = 1; graph->edge[4].dest = 4; graph->edge[4].weight = 2;
    graph->edge[5].src = 3; graph->edge[5].dest = 2; graph->edge[5].weight = 5;
    graph->edge[6].src = 3; graph->edge[6].dest = 1; graph->edge[6].weight = 1;
    graph->edge[7].src = 4; graph->edge[7].dest = 3; graph->edge[7].weight = -3;
    
    bellmanFord(graph, 0); 

    printf("\n--- Test Negative Cycle ---\n");
    V = 3; E = 3;
    struct Graph* graph_cycle = createGraph(V, E);
    graph_cycle->edge[0].src = 0; graph_cycle->edge[0].dest = 1; graph_cycle->edge[0].weight = 1;
    graph_cycle->edge[1].src = 1; graph_cycle->edge[1].dest = 2; graph_cycle->edge[1].weight = -1;
    graph_cycle->edge[2].src = 2; graph_cycle->edge[2].dest = 0; graph_cycle->edge[2].weight = -1;
    bellmanFord(graph_cycle, 0);
    free(graph_cycle->edge);
    free(graph_cycle);

    free(graph->edge);
    free(graph);
    
    return 0;
}