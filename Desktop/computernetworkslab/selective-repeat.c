#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

int main() {
    int n, w;  // total frames, window size
    printf("Enter total number of frames: ");
    scanf("%d", &n);
    printf("Enter window size: ");
    scanf("%d", &w);

    bool ack[n+1]; // ACK array (1-based index)
    int frame;      // current frame
    srand(time(0)); // seed random for simulating frame loss

    for(int i = 1; i <= n; i++)
        ack[i] = false;

    printf("\nSelective Repeat ARQ Simulation\n\n");

    int base = 1;
    while (base <= n) {
        int next_frame = base;
        printf("Sender sends frames: ");
        // Send all frames in window
        while (next_frame < base + w && next_frame <= n) {
            printf("%d ", next_frame);
            next_frame++;
        }
        printf("\n");

        // Simulate receiver with 20% frame loss
        for (int i = base; i < base + w && i <= n; i++) {
            if (!ack[i]) {
                int lost = rand() % 100 < 20; // 20% chance frame is lost
                if (lost) {
                    printf("Frame %d lost at receiver.\n", i);
                    ack[i] = false;
                } else {
                    printf("Frame %d received successfully.\n", i);
                    ack[i] = true;
                }
            }
        }

        // Send acknowledgments for successfully received frames
        printf("Receiver sends ACKs: ");
        for (int i = base; i < base + w && i <= n; i++) {
            if (ack[i])
                printf("%d ", i);
        }
        printf("\n\n");

        // Slide window past acknowledged frames
        while (base <= n && ack[base])
            base++;
    }

    printf("All frames sent and acknowledged successfully!\n");
    return 0;
}

