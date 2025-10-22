#include <stdio.h>

int main() {
    int inputBits[20], stuffedBits[30];
    int i, j, k, count, frameSize;

    printf("Enter frame size (e.g., 8): ");
    scanf("%d", &frameSize);

    printf("Enter the frame bits (0s and 1s): ");
    for (i = 0; i < frameSize; i++)
        scanf("%d", &inputBits[i]);

    i = 0;
    j = 0;
    count = 1;

    while (i < frameSize) {
        if (inputBits[i] == 1) {
            stuffedBits[j] = inputBits[i];

            for (k = i + 1; k < frameSize && inputBits[k] == 1 && count < 5; k++) {
                j++;
                stuffedBits[j] = inputBits[k];
                count++;

                if (count == 5) {
                    j++;
                    stuffedBits[j] = 0; // Bit stuffing
                }

                i = k;
            }
        } else {
            stuffedBits[j] = inputBits[i];
        }

        i++;
        j++;
        count = 1;
    }

    printf("\nAfter Bit Stuffing: ");
    for (i = 0; i < j; i++)
        printf("%d", stuffedBits[i]);

    printf("\n");

    return 0;
}

