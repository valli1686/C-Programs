#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

void sender(int total_frames);
bool receiver(int frame_no);

int main() {
    int n;
    srand(time(0)); // Seed random number generator for simulating ACK loss

    printf("Enter total number of frames to send: ");
    scanf("%d", &n);

    sender(n); // Start Stop-and-Wait simulation

    return 0;
}

void sender(int total_frames) { 
    // Sends one frame at a time and waits for ACK
    int i = 1;

    while (i <= total_frames) {
        printf("\nSender: Sending frame %d", i);

        bool ack = receiver(i); // Simulate receiving frame and ACK

        if (ack) {
            printf("\nReceiver: ACK %d received by sender", i);
            i++; // Move to next frame if ACK received
        } else {
            printf("\nReceiver: ACK %d lost! Retransmitting frame %d...", i, i);
        }
    }

    printf("\n\nAll %d frames successfully transmitted!\n", total_frames);
}

bool receiver(int frame_no) { 
    // Randomly simulates frame reception and ACK
    int r = rand() % 10;

    if (r < 2) { // 20% chance of ACK/frame loss
        return false; // Simulate lost ACK
    } else {
        printf("\nReceiver: Frame %d received successfully", frame_no);
        return true; // ACK received
    }
}

