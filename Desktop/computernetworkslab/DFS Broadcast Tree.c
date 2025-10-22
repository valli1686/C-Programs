#include <stdio.h>
#define MAX 10

int vis[MAX];

// DFS to traverse the broadcast tree
void dfs(int g[MAX][MAX], int n, int v) {
    int i;
    vis[v] = 1;            // Mark current node as visited
    printf("%d ", v);      // Print node (simulate broadcast)
    
    // Visit all connected and unvisited neighbors
    for(i = 0; i < n; i++) {
        if(g[v][i] && !vis[i]) {
            dfs(g, n, i);  // Recursive call for children
        }
    }
}

int main() {
    int n, i, j, s;
    int g[MAX][MAX];

    printf("Enter number of hosts/nodes: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (1 if connected, 0 if not):\n");
    for(i = 0; i < n; i++) {
        for(j = 0; j < n; j++) {
            scanf("%d", &g[i][j]);
        }
        vis[i] = 0; // Initialize visited array
    }

    printf("Enter source node for broadcast: ");
    scanf("%d", &s);

    printf("Broadcast tree traversal starting from node %d:\n", s);
    dfs(g, n, s);

    return 0;
}

