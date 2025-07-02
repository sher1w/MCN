#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <stack>
using namespace std;

const int MAX = 50;

struct Edge {
    int to, cost;
    bool operator>(const Edge &e) const {
        return cost > e.cost; // For min-heap
    }
};

vector<Edge> graph[MAX]; // Adjacency list
int dist[MAX];           // Shortest distance from source
int parent[MAX];         // To reconstruct path
bool visited[MAX];       // Track visited nodes
int n, edges;            // Number of routers and connections

void dijkstra(int source) {
    for (int i = 1; i <= n; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[source] = 0;
    priority_queue<Edge, vector<Edge>, greater<Edge>> pq;
    pq.push({source, 0});

    while (!pq.empty()) {
        int node = pq.top().to;
        pq.pop();

        if (visited[node]) continue;
        visited[node] = true;

        for (Edge edge : graph[node]) {
            int next = edge.to;
            int cost = edge.cost;

            if (!visited[next] && dist[node] + cost < dist[next]) {
                dist[next] = dist[node] + cost;
                parent[next] = node;
                pq.push({next, dist[next]});
            }
        }
    }
}

void printPath(int src, int dest) {
    if (dist[dest] == INT_MAX) {
        cout << "No path from " << src << " to " << dest << endl;
        return;
    }

    stack<int> path;
    int current = dest;
    while (current != -1) {
        path.push(current);
        current = parent[current];
    }

    cout << "Path from " << src << " to " << dest << ": ";
    while (!path.empty()) {
        cout << path.top();
        path.pop();
        if (!path.empty()) cout << " -> ";
    }
    cout << " (Cost: " << dist[dest] << ")\n";
}

int main() {
    cout << "Enter number of routers: ";
    cin >> n;
    cout << "Enter number of connections: ";
    cin >> edges;

    cout << "Enter each connection (from to cost):\n";
    for (int i = 0; i < edges; i++) {
        int a, b, cost;
        cin >> a >> b >> cost;
        graph[a].push_back({b, cost});
        graph[b].push_back({a, cost}); // Undirected
    }

    int source;
    cout << "Enter source router: ";
    cin >> source;

    dijkstra(source);

    cout << "\nShortest paths from router " << source << ":\n";
    for (int i = 1; i <= n; i++) {
        if (i != source)
            printPath(source, i);
    }

    return 0;
}
