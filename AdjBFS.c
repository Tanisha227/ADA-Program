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

struct Queue {
    int front, rear, size;
    unsigned capacity;
    int* array;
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

struct Queue* createQueue(unsigned capacity) {
    struct Queue* queue = (struct Queue*)malloc(sizeof(struct Queue));
    queue->capacity = capacity;
    queue->front = queue->size = 0;
    queue->rear = capacity - 1; 
    queue->array = (int*)malloc(queue->capacity * sizeof(int));
    return queue;
}

int isEmpty(struct Queue* queue) { return (queue->size == 0); }

void enqueue(struct Queue* queue, int item) {
    if (queue->size == queue->capacity) return; 
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->array[queue->rear] = item;
    queue->size = queue->size + 1;
}

int dequeue(struct Queue* queue) {
    if (isEmpty(queue)) return -1;
    int item = queue->array[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size = queue->size - 1;
    return item;
}

void BFS(struct Graph* graph, int startNode) {
    printf("\n--- Breadth First Traversal (BFS) starting from node %d ---\n", startNode);
    
    int V = graph->V;
    int* visited = (int*)calloc(V, sizeof(int)); 
    struct Queue* queue = createQueue(V);

    visited[startNode] = 1;
    enqueue(queue, startNode);

    while (!isEmpty(queue)) {
        int u = dequeue(queue);
        printf("%d ", u);

        struct AdjListNode* current = graph->array[u].head;
        while (current != NULL) {
            int v = current->dest;

            if (visited[v] == 0) {
                visited[v] = 1;
                enqueue(queue, v);
            }
            current = current->next;
        }
    }
    printf("\n");
    
    free(visited);
    free(queue->array);
    free(queue);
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

    BFS(graph, startNode); 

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