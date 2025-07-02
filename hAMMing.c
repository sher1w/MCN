#include <stdio.h>

#define DATA_BITS 4
#define TOTAL_BITS 7

// Function to encode 4-bit data using Hamming(7,4)
void encodeHamming(int data[]) {
    int code[7];

    // Place data bits at positions 3, 5, 6, 7 (index 2, 4, 5, 6)
    code[2] = data[0];  // d1
    code[4] = data[1];  // d2
    code[5] = data[2];  // d3
    code[6] = data[3];  // d4

    // Calculate parity bits for positions 1, 2, and 4 (index 0, 1, 3)
    code[0] = code[2] ^ code[4] ^ code[6];  // p1
    code[1] = code[2] ^ code[5] ^ code[6];  // p2
    code[3] = code[4] ^ code[5] ^ code[6];  // p4

    printf("\nEncoded 7-bit Hamming Code:\n");
    for (int i = 0; i < TOTAL_BITS; i++) {
        printf("%d", code[i]);
    }
    printf("\n");
}

// Function to check and correct received Hamming code
void checkHamming(int recv[]) {
    // Calculate parity bits again to find error position
    int p1 = recv[0] ^ recv[2] ^ recv[4] ^ recv[6];
    int p2 = recv[1] ^ recv[2] ^ recv[5] ^ recv[6];
    int p4 = recv[3] ^ recv[4] ^ recv[5] ^ recv[6];

    // Error position in binary: p4p2p1
    int errorPos = p1 * 1 + p2 * 2 + p4 * 4;

    if (errorPos == 0) {
        printf("\nNo error in received data.\n");
    } else {
        printf("\nError found at position: %d\n", errorPos);
        // Correct the bit by flipping it
        recv[errorPos - 1] ^= 1;

        printf("Corrected data:\n");
        for (int i = 0; i < TOTAL_BITS; i++) {
            printf("%d", recv[i]);
        }
        printf("\n");
    }
}

int main() {
    int data[DATA_BITS];
    int recv[TOTAL_BITS];

    // Input 4-bit data
    printf("Enter 4 data bits (0 or 1):\n");
    for (int i = 0; i < DATA_BITS; i++) {
        scanf("%d", &data[i]);
    }

    // Encode and display Hamming code
    encodeHamming(data);

    // Input 7-bit received data
    printf("\nEnter 7 received bits (0 or 1):\n");
    for (int i = 0; i < TOTAL_BITS; i++) {
        scanf("%d", &recv[i]);
    }

    // Check and correct received data
    checkHamming(recv);

    return 0;
}
