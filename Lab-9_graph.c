#include <stdio.h>
#include <stdbool.h>

#define MAX 10

int adj[MAX][MAX];
bool visited[MAX];
int numVertices;


int queue[MAX];
int front = -1, rear = -1;

void enqueue(int vertex) {
    if (rear == MAX - 1) return;
    if (front == -1) front = 0;
    queue[++rear] = vertex;
}

int dequeue() {
    if (front == -1 || front > rear) return -1;
    return queue[front++];
}

void resetVisited() {
    for (int i = 0; i < numVertices; i++) {
        visited[i] = false;
    }
}

void addEdge(int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1;
}

void BFS(int startVertex) {
    resetVisited();
    front = rear = -1;

    visited[startVertex] = true;
    enqueue(startVertex);

    while (front <= rear && front != -1) {
        int current = dequeue();

        for (int i = 0; i < numVertices; i++) {
            if (adj[current][i] == 1 && !visited[i]) {
                visited[i] = true;
                enqueue(i);
            }
        }
    }
}


void DFS(int vertex) {
    visited[vertex] = true;

    for (int i = 0; i < numVertices; i++) {
        if (adj[vertex][i] == 1 && !visited[i]) {
            DFS(i);
        }
    }
}


bool isAllVisited() {
    for (int i = 0; i < numVertices; i++) {
        if (!visited[i]) {
            return false;
        }
    }
    return true;
}

bool isConnectedBFS() {
    if (numVertices == 0) return true;
    BFS(0);
    return isAllVisited();
}


bool isConnectedDFS() {
    if (numVertices == 0) return true;
    resetVisited();
    DFS(0);
    return isAllVisited();
}

int main() {
    numVertices = 5;

    for (int i = 0; i < numVertices; i++) {
        for (int j = 0; j < numVertices; j++) {
            adj[i][j] = 0;
        }
    }


    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);


    printf("--- Test 1 (Vertex 4 is isolated) ---\n");
    printf("Using BFS: Graph is %s\n", isConnectedBFS() ? "Connected" : "NOT Connected");
    printf("Using DFS: Graph is %s\n", isConnectedDFS() ? "Connected" : "NOT Connected");


    addEdge(2, 4);
    printf("\n--- Test 2 (After adding edge 2-4) ---\n");
    printf("Using BFS: Graph is %s\n", isConnectedBFS() ? "Connected" : "NOT Connected");
    printf("Using DFS: Graph is %s\n", isConnectedDFS() ? "Connected" : "NOT Connected");

    return 0;
}
