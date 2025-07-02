#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define MAX 50
#define INF INT_MAX

typedef struct {
    int to;
    int cost;
} Edge;

Edge graph[MAX][MAX]; // Adjacency matrix for simplicity in C
int edgeCount[MAX];   // Number of edges for each node

int dist[MAX];
int parent[MAX];
bool visited[MAX];
int n, edges;

void addEdge(int from, int to, int cost) {
    graph[from][edgeCount[from]].to = to;
    graph[from][edgeCount[from]].cost = cost;
    edgeCount[from]++;

    graph[to][edgeCount[to]].to = from; // Undirected graph
    graph[to][edgeCount[to]].cost = cost;
    edgeCount[to]++;
}

int getMinNode() {
    int minDist = INF, minIndex = -1;
    for (int i = 1; i <= n; i++) {
        if (!visited[i] && dist[i] < minDist) {
            minDist = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

void dijkstra(int source) {
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[source] = 0;

    for (int count = 1; count <= n; count++) {
        int u = getMinNode();
        if (u == -1) break;

        visited[u] = true;

        for (int i = 0; i < edgeCount[u]; i++) {
            int v = graph[u][i].to;
            int cost = graph[u][i].cost;

            if (!visited[v] && dist[u] + cost < dist[v]) {
                dist[v] = dist[u] + cost;
                parent[v] = u;
            }
        }
    }
}

void printPath(int src, int dest) {
    if (dist[dest] == INF) {
        printf("No path from %d to %d\n", src, dest);
        return;
    }

    int path[MAX], top = -1, current = dest;
    while (current != -1) {
        path[++top] = current;
        current = parent[current];
    }

    printf("Path from %d to %d: ", src, dest);
    while (top >= 0) {
        printf("%d", path[top--]);
        if (top >= 0) printf(" -> ");
    }
    printf(" (Cost: %d)\n", dist[dest]);
}

int main() {
    printf("Enter number of routers: ");
    scanf("%d", &n);
    printf("Enter number of connections: ");
    scanf("%d", &edges);

    for (int i = 0; i < edges; i++) {
        int a, b, cost;
        printf("Enter connection %d (from to cost): ", i + 1);
        scanf("%d %d %d", &a, &b, &cost);
        addEdge(a, b, cost);
    }

    int source;
    printf("Enter source router: ");
    scanf("%d", &source);

    dijkstra(source);

    printf("\nShortest paths from router %d:\n", source);
    for (int i = 1; i <= n; i++) {
        if (i != source)
            printPath(source, i);
    }

    return 0;
}
