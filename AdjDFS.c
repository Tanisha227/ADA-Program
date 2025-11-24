#include <stdio.h>
#include <stdlib.h>

struct AdjListNode {
    int dest;
    struct AdjListNode* next;
};

struct AdjList {
    struct AdjListNode* head;
};

struct Graph {
    int V;
    struct AdjList* array;
};

struct AdjListNode* newAdjListNode(int dest) {
    struct AdjListNode* newNode = (struct AdjListNode*)malloc(sizeof(struct AdjListNode));
    newNode->dest = dest;
    newNode->next = NULL;
    return newNode;
}

struct Graph* createGraph(int V) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->V = V;
    graph->array = (struct AdjList*)malloc(V * sizeof(struct AdjList));
    for (int i = 0; i < V; ++i)
        graph->array[i].head = NULL;
    return graph;
}

void addEdge(struct Graph* graph, int src, int dest) {
    struct AdjListNode* newNode = newAdjListNode(dest);
    newNode->next = graph->array[src].head;
    graph->array[src].head = newNode;

    newNode = newAdjListNode(src);
    newNode->next = graph->array[dest].head;
    graph->array[dest].head = newNode;
}

void DFS_Util(struct Graph* graph, int u, int visited[]) {
    visited[u] = 1;
    printf("%d ", u);

    struct AdjListNode* current = graph->array[u].head;
    while (current != NULL) {
        int v = current->dest;
        if (visited[v] == 0) {
            DFS_Util(graph, v, visited);
        }
        current = current->next;
    }
}

void DFS(struct Graph* graph, int startNode) {
    printf("\n--- Depth First Traversal (DFS) starting from node %d ---\n", startNode);
    
    int V = graph->V;
    int* visited = (int*)calloc(V, sizeof(int)); 

    DFS_Util(graph, startNode, visited);
    
    printf("\n");
    free(visited);
}

int main() {
    int V = 5;
    struct Graph* graph = createGraph(V);
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 2, 4);
    addEdge(graph, 3, 4);
    addEdge(graph, 1, 2);

    int startNode = 0;
    printf("Graph has %d vertices (0 to %d) and edges:\n(0-1), (0-2), (1-3), (2-4), (3-4), (1-2)\n", V, V-1);

    DFS(graph, startNode); 

    for (int i = 0; i < V; ++i) {
        struct AdjListNode* current = graph->array[i].head;
        while (current != NULL) {
            struct AdjListNode* next = current->next;
            free(current);
            current = next;
        }
    }
    free(graph->array);
    free(graph);

    return 0;
}