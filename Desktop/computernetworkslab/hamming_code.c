#include <stdio.h>
#include <math.h>

// Function to calculate number of parity bits required
int pBits(int m) {
    int r = 0;
    while ((1 << r) < (m + r + 1))
        r++;
    return r;
}

int main() {
    int m, i, k;

    printf("Enter number of data bits: ");
    scanf("%d", &m);

    int d[m];
    printf("Enter data bits (LSB first):\n");
    for (i = 0; i < m; i++)
        scanf("%d", &d[i]);

    int r = pBits(m);
    int n = m + r;
    int c[n + 1];  // Hamming code array (1-based index)
    int j = 0;

    // Place data and parity bits
    for (i = 1; i <= n; i++) {
        if ((i & (i - 1)) == 0)
            c[i] = 0;  // parity bit positions
        else
            c[i] = d[j++];  // data bit positions
    }

    // Calculate parity bits
    for (i = 0; i < r; i++) {
        int pos = 1 << i;
        int p = 0;
        for (k = pos; k <= n; k++) {
            if (k & pos)
                p ^= c[k];
        }
        c[pos] = p;
    }

    printf("\nHamming Code: ");
    for (i = n; i >= 1; i--)
        printf("%d", c[i]);
    printf("\n");

    // Introduce error if needed
    int ePos;
    printf("\nEnter error position (0 for none): ");
    scanf("%d", &ePos);
    if (ePos != 0 && ePos <= n)
        c[ePos] ^= 1;

    // Detect error
    int e = 0;
    for (i = 0; i < r; i++) {
        int pos = 1 << i;
        int p = 0;
        for (k = pos; k <= n; k++) {
            if (k & pos)
                p ^= c[k];
        }
        if (p != 0)
            e += pos;
    }

    printf("\nReceived Code: ");
    for (i = n; i >= 1; i--)
        printf("%d", c[i]);

    if (e == 0)
        printf("\nNo error detected.\n");
    else {
        printf("\nError at position: %d\n", e);
        c[e] ^= 1;  // Correct the error
        printf("Corrected Code: ");
        for (i = n; i >= 1; i--)
            printf("%d", c[i]);
        printf("\n");
    }

    return 0;
}

