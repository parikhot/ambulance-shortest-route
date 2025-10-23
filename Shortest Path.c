#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include <ctype.h>

#define V 9 
#define MAX_COST INT_MAX

int minDistance(int dist[], bool sptSet[]);
void printPath(int parent[], int j, int graph[V][V]);
void printFinalRoute(int dist[], int parent[], int graph[V][V], int src, int dest);
void dijkstra(int graph[V][V], int src, int dest);
int getNodeIndex(char nodeChar);

int getNodeIndex(char nodeChar) {
    if (nodeChar >= 'A' && nodeChar <= 'I') return nodeChar - 'A';
    return -1;
}

int minDistance(int dist[], bool sptSet[]) {
    int min = MAX_COST, min_index = -1;
    for (int v = 0; v < V; v++) {
        if (!sptSet[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

void printPath(int parent[], int j, int graph[V][V]) {
    if (parent[j] == -1) {
        printf("%c", (char)('A' + j));
        return;
    }
    printPath(parent, parent[j], graph);
    int prev = parent[j], current = j;
    printf(" -> %c (Cost: %d)", (char)('A' + current), graph[prev][current]);
}

void printFinalRoute(int dist[], int parent[], int graph[V][V], int src, int dest) {
    if (dist[dest] == MAX_COST) {
        printf("Destination %c is unreachable from %c.\n", 'A' + dest, 'A' + src);
        return;
    }
    printf("\n--- SHORTEST EMERGENCY ROUTE ---\n");
    printf("Source: %c\nDestination: %c\n", 'A' + src, 'A' + dest);
    printf("Total Time: %d minutes\n", dist[dest]);
    printf("Route: [");
    printPath(parent, dest, graph);
    printf("]\n");
}

void dijkstra(int graph[V][V], int src, int dest) {
    int dist[V], parent[V];  
    bool sptSet[V];
    for (int i = 0; i < V; i++) {
        dist[i] = MAX_COST;
        sptSet[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    printf("\n--- ROUTE ANALYSIS & HANDLING ---\n");
    printf("Checking roads for blockages or invalid (negative) times...\n");

    // Scan the graph once to show blocked or negative edges
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (graph[i][j] < 0) {
                printf("⚠  Negative time detected on road %c → %c (Invalid for Dijkstra, ignoring)\n",
                       'A' + i, 'A' + j);
                graph[i][j] = 0; // ignore by setting to 0
            }
            else if (graph[i][j] == 0 && i != j) {
                printf("🚫 Road blocked between %c and %c.\n", 'A' + i, 'A' + j);
            }
        }
    }

    printf("\nStarting shortest path computation...\n");

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, sptSet);
        if (u == -1 || dist[u] == MAX_COST) break;
        if (u == dest) break; 
        sptSet[u] = true;

        for (int v = 0; v < V; v++) {
            if (!sptSet[v] && graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }
    printFinalRoute(dist, parent, graph, src, dest);
}

int main() {
    int graph[V][V] = {
        {0, 4, 0, 0, 0, 0, 0, 8, 0},
        {4, 0, 8, 0, 0, 0, 0, 11, 0},
        {0, 8, 0, 7, 0, 4, 0, 0, 2},
        {0, 0, 7, 0, 9, 14, 0, 0, 0},
        {0, 0, 0, 9, 0, 10, 0, 0, 0},
        {0, 0, 4, 14, 10, 0, 2, 0, 0},
        {0, 0, 0, 0, 0, 2, 0, 1, 6},
        {8, 11, 0, 0, 0, 0, 1, 0, 7},
        {0, 0, 2, 0, 0, 0, 6, 7, 0}
    };

    char start_char, end_char;
    int src_index, dest_index;
    
    printf("Available Nodes: A, B, C, D, E, F, G, H, I\n");

    do {
        printf("Enter starting node: ");
        scanf(" %c", &start_char);
        start_char = toupper(start_char);
        src_index = getNodeIndex(start_char);
    } while (src_index == -1);

    do {
        printf("Enter destination node: ");
        scanf(" %c", &end_char);
        end_char = toupper(end_char);
        dest_index = getNodeIndex(end_char);
    } while (dest_index == -1);

    dijkstra(graph, src_index, dest_index);
    return 0;
}