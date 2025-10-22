#include <stdio.h>
#include <limits.h>
#define V 10

// Function to find vertex with minimum distance
int minDist(int d[], int vis[], int n) {
    int m = INT_MAX, mi = -1, v;
    for (v = 0; v < n; v++) {
        if (!vis[v] && d[v] <= m) {
            m = d[v];
            mi = v;
        }
    }
    return mi;
}

// Dijkstra's algorithm
void dijkstra(int g[V][V], int s, int n) {
    int d[V], vis[V], i, v, c, u;

    // Initialize distances as INFINITE and visited as false
    for (i = 0; i < n; i++) {
        d[i] = INT_MAX;
        vis[i] = 0;
    }

    d[s] = 0; // Distance from source to itself is 0

    for (c = 0; c < n - 1; c++) {
        u = minDist(d, vis, n);
        vis[u] = 1;

        // Update distances of adjacent vertices
        for (v = 0; v < n; v++) {
            if (!vis[v] && g[u][v] && d[u] != INT_MAX && d[u] + g[u][v] < d[v]) {
                d[v] = d[u] + g[u][v];
            }
        }
    }

    printf("\nVertex\tDistance from Source\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\n", i, d[i]);
    }
}

int main() {
    int n, g[V][V], src, i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 if no edge):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &g[i][j]);
        }
    }

    printf("Enter source vertex: ");
    scanf("%d", &src);

    dijkstra(g, src, n); // Call Dijkstra's algorithm

    return 0;
}

