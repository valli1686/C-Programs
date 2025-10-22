#include <stdio.h>
#include <limits.h>
#define MAX 10

int main() {
    int n, i, j, k;
    int cost[MAX][MAX], dist[MAX][MAX], nextHop[MAX][MAX];

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter cost matrix (0 if no direct path, use a large value like 9999 for INF):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &cost[i][j]);
            dist[i][j] = cost[i][j]; // Initialize distance matrix
            if (cost[i][j] != 0 && cost[i][j] != INT_MAX) {
                nextHop[i][j] = j; // Initialize next hop
            } else {
                nextHop[i][j] = -1;
            }
        }
    }

    // Distance Vector Algorithm
    for (k = 0; k < n; k++) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    nextHop[i][j] = nextHop[i][k];
                }
            }
        }
    }

    // Print routing table for each node
    for (i = 0; i < n; i++) {
        printf("\nRouting table for node %d:\n", i);
        printf("Destination\tNext Hop\tDistance\n");
        for (j = 0; j < n; j++) {
            if (i != j) {
                printf("%d\t\t", j);
                if (nextHop[i][j] != -1) {
                    printf("%d\t\t", nextHop[i][j]);
                } else {
                    printf("-\t\t");
                }
                printf("%d\n", dist[i][j]);
            }
        }
    }

    return 0;
}

