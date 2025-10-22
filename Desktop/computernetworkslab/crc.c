#include <stdio.h>
#include <string.h>

// Function to perform XOR operation for CRC
void xor_op(char a[], char b[], int n) {
    for (int i = 0; i < n; i++) {
        a[i] = (a[i] == b[i]) ? '0' : '1';
    }
}

// Function to compute CRC code
void crc(char data[], char gen[], char crcCode[]) {
    int n = strlen(gen);
    int m = strlen(data);
    char temp[200];
    char remainder[200];

    // Step 1: Append (n-1) zeros to data
    strcpy(temp, data);
    for (int i = 0; i < n - 1; i++)
        temp[m + i] = '0';
    temp[m + n - 1] = '\0';

    // Step 2: Initialize remainder
    strncpy(remainder, temp, n);
    remainder[n] = '\0';

    // Step 3: Perform Mod-2 Division
    for (int i = 0; i < m; i++) {
        if (remainder[0] == '1')
            xor_op(remainder, gen, n);

        for (int j = 0; j < n - 1; j++)
            remainder[j] = remainder[j + 1];

        remainder[n - 1] = temp[i + n];
    }

    // Step 4: CRC code is last (n-1) bits
    for (int i = 0; i < n - 1; i++)
        crcCode[i] = remainder[i];
    crcCode[n - 1] = '\0';
}

int main() {
    char data[100];
    char crc12[20], crc16[20], crcCCITT[20];
    char crc12Gen[] = "1100000001111";
    char crc16Gen[] = "11000000000000101";
    char crcCCITTGen[] = "10001000000100001";

    printf("Enter data in binary (e.g., 11101): ");
    scanf("%s", data);

    crc(data, crc12Gen, crc12);
    crc(data, crc16Gen, crc16);
    crc(data, crcCCITTGen, crcCCITT);

    printf("CRC-12 Code    : %s\n", crc12);
    printf("CRC-16 Code    : %s\n", crc16);
    printf("CRC-CCITT Code : %s\n", crcCCITT);

    return 0;
}

