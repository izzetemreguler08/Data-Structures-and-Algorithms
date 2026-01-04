#include <stdio.h>
#include <stdlib.h>

#define MAX 10

// ---> KUYRUK YAPISI (BFS Icin) <---
int queue[MAX];
int front = -1;
int rear = -1;

void enqueue(int vertex) {
    if (rear == MAX - 1) return;
    if (front == -1) front = 0;
    queue[++rear] = vertex;
}

int dequeue() {
    if (front == -1 || front > rear) return -1;
    return queue[front++];
}

int isQueueEmpty() {
    return (front == -1 || front > rear);
}

// ---> DFS (Recursive) <---
void DFS(int u, int visited[], int graph[][MAX], int nodeCount) {
    visited[u] = 1;
    printf("%d ", u);

    for (int v = 0; v < nodeCount; v++) {
        if (graph[u][v] == 1 && !visited[v]) {
            DFS(v, visited, graph, nodeCount);
        }
    }
}

// ---> BFS (Iterative) <---
void BFS(int startNode, int visited[], int graph[][MAX], int nodeCount) {
    enqueue(startNode);
    visited[startNode] = 1;

    while (!isQueueEmpty()) {
        int u = dequeue();
        printf("%d ", u);

        for (int v = 0; v < nodeCount; v++) {
            if (graph[u][v] == 1 && !visited[v]) {
                visited[v] = 1;
                enqueue(v);
            }
        }
    }
}

void resetVisited(int visited[], int n) {
    for (int i = 0; i < n; i++) visited[i] = 0;
}

int main() {
    int nodeCount = 5;
    int visited[MAX] = {0};

    
    int graph[MAX][MAX] = {
        {0, 1, 1, 0, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 0, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 0, 0, 0}
    };

    printf("DFS Ciktisi: ");
    DFS(0, visited, graph, nodeCount);
    printf("\n");

    // BFS icin durumu sifirla
    resetVisited(visited, nodeCount);
    front = -1; 
    rear = -1;

    printf("BFS Ciktisi: ");
    BFS(0, visited, graph, nodeCount);
    printf("\n");

    return 0;
}
