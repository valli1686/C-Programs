#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

void sender(int total_frames, int window_size);
void receiver(int frame_no, bool *ack);

int main() {
    srand(time(0));   // Seed random number generator for simulating frame loss
    int n, w;

    printf("Enter total number of frames: ");
    scanf("%d", &n);

    printf("Enter window size: ");
    scanf("%d", &w);

    printf("\nGo-Back-N Simulation\n");
    sender(n, w);   // Start sender function to simulate Go-Back-N protocol

    return 0;
}

void sender(int total_frames, int window_size) { 
    int base = 0, i, next_seq_num = 0; 
    bool ack[total_frames]; 

    for (i = 0; i < total_frames; i++)
        ack[i] = false; 

    while (base < total_frames) {  // Continue until all frames are sent and acknowledged
        while (next_seq_num < base + window_size && next_seq_num < total_frames) { 
            printf("Sending frame %d\n", next_seq_num); 
            receiver(next_seq_num, ack);  // Call receiver for each frame
            next_seq_num++; 
        } 

        for (i = base; i < next_seq_num; i++) {  // Check for acknowledgments
            if (ack[i]) { 
                printf("Acknowledgment received for frame %d\n", i); 
            } else { // If a frame is lost, resend from that frame onward
                printf("Frame %d lost. Resending from frame %d\n", i, i); 
                next_seq_num = i; 
                break; 
            }
        } 

        while (ack[base] && base < total_frames)
            base++; 
    } 

    printf("All frames sent successfully!\n"); 
}

void receiver(int frame_no, bool *ack) { 
    int r = rand() % 100; 
    if (r < 20) {  // Simulate 20% chance of frame loss
        printf("Frame %d lost during transmission\n", frame_no); 
        ack[frame_no] = false; 
    } else { 
        printf("Frame %d received\n", frame_no); 
        ack[frame_no] = true; 
    } 
}

