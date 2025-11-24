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
    struct AdjList* adjListArray;
    int** adjMatrix; 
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

    graph->adjListArray = (struct AdjList*)malloc(V * sizeof(struct AdjList));
    for (int i = 0; i < V; ++i)
        graph->adjListArray[i].head = NULL;

    graph->adjMatrix = (int**)malloc(V * sizeof(int*));
    for (int i = 0; i < V; ++i) {
        graph->adjMatrix[i] = (int*)malloc(V * sizeof(int));
        for (int j = 0; j < V; ++j) {
            graph->adjMatrix[i][j] = 0; 
        }
    }
    
    return graph;
}

void addEdge(struct Graph* graph, int src, int dest) {
    struct AdjListNode* newNode = newAdjListNode(dest);
    newNode->next = graph->adjListArray[src].head;
    graph->adjListArray[src].head = newNode;

    newNode = newAdjListNode(src);
    newNode->next = graph->adjListArray[dest].head;
    graph->adjListArray[dest].head = newNode;
    
    graph->adjMatrix[src][dest] = 1;
    graph->adjMatrix[dest][src] = 1;
}

void printGraph(struct Graph* graph) {
    printf("\n--- Adjacency List Representation ---\n");
    for (int v = 0; v < graph->V; ++v) {
        struct AdjListNode* pCrawl = graph->adjListArray[v].head;
        printf("Vertex %d:", v);
        while (pCrawl) {
            printf(" -> %d", pCrawl->dest);
            pCrawl = pCrawl->next;
        }
        printf("\n");
    }

    printf("\n--- Adjacency Matrix Representation ---\n");
    for (int i = 0; i < graph->V; i++) {
        for (int j = 0; j < graph->V; j++) {
            printf("%3d", graph->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int V, E; 

    printf("Enter the number of vertices (V): ");
    scanf("%d", &V);

    printf("Enter the number of edges (E): ");
    scanf("%d", &E);

    struct Graph* graph = createGraph(V);

    printf("Enter the edges (Source Destination, e.g., 0 1):\n");
    for (int i = 0; i < E; i++) {
        int src, dest;
        printf("Edge %d: ", i + 1);
        scanf("%d %d", &src, &dest);
        if (src >= 0 && src < V && dest >= 0 && dest < V) {
            addEdge(graph, src, dest);
        } else {
            printf("Invalid vertex index. Skipping this edge.\n");
        }
    }

    printGraph(graph);

    for (int i = 0; i < V; ++i) {
        free(graph->adjMatrix[i]);
        struct AdjListNode* current = graph->adjListArray[i].head;
        while (current != NULL) {
            struct AdjListNode* next = current->next;
            free(current);
            current = next;
        }
    }
    free(graph->adjMatrix);
    free(graph->adjListArray);
    free(graph);

    return 0;
}