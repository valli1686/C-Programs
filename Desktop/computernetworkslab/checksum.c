#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int sender(char data[][10], int size) {
    int sum = 0, checksum, i;
    printf("\n**** SENDER SIDE ****\n");
    for (i = 0; i < size; i++)
        sum += atoi(data[i]);  // convert binary string to integer sum

    printf("SUM IS: %d", sum);
    checksum = ~sum;  // 1's complement
    printf("\nCHECKSUM IS: %d\n", checksum);

    return checksum;
}

void receiver(char data[][10], int size, int senderChecksum) {
    int sum = 0, finalChecksum, i;
    printf("\n**** RECEIVER SIDE ****\n");
    for (i = 0; i < size; i++)
        sum += atoi(data[i]);

    printf("SUM IS: %d", sum);
    sum += senderChecksum;
    finalChecksum = ~sum;
    printf("\nCHECKSUM IS: %d\n", finalChecksum);
}

int main() {
    int numStrings, i;
    int checksumValue;

    printf("ENTER SIZE OF THE ARRAY: ");
    scanf("%d", &numStrings);

    char binaryData[10][10];  // array of strings
    printf("ENTER THE ELEMENTS OF THE ARRAY TO CALCULATE CHECKSUM:\n");
    for (i = 0; i < numStrings; i++)
        scanf("%s", binaryData[i]);

    checksumValue = sender(binaryData, numStrings);
    receiver(binaryData, numStrings, checksumValue);

    return 0;
}

