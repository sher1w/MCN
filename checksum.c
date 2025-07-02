#include <stdio.h>
#include <string.h>

#define BITS 4

// Adds two 4-bit binary numbers
void addBinary(char a[], char b[], char result[]) {
    int carry = 0;
    for (int i = BITS - 1; i >= 0; i--) {
        int bit1 = a[i] - '0'; // YOU CONVERTING INTO A INTEEGER BY DOING THIS
        int bit2 = b[i] - '0'; // YOU ARE CONVERTING INTO A INTEGER 
        int sum = bit1 + bit2 + carry;
        result[i] = (sum % 2) + '0'; // YOU ARE CONVERTING INTO A CHARACTER BY DOING THIS
        carry = sum / 2; 
    }

    // If carry remains, add it
    if (carry == 1) {
        char carryBits[BITS + 1] = "0001";//n C, strings are character arrays 
        //that must end with a null character '\0' to mark the end of the string. 
        //So, if BITS = 4, and we want to store a 4-digit binary string like "0001":
        addBinary(result, carryBits, result);  // Recursive addition
    }
    result[BITS] = '\0';
}

// Flips bits (1's complement)
void getChecksum(char sum[], char checksum[]) {
    for (int i = 0; i < BITS; i++) {
        checksum[i] = (sum[i] == '0') ? '1' : '0';
    }
    checksum[BITS] = '\0';
}

int main() {
    int option;
    while (1) {
        printf("\nChecksum Menu:\n");
        printf("1. Transmitter\n");
        printf("2. Receiver\n");
        printf("3. Exit\n");
        printf("Choose option: ");
        scanf("%d", &option);

        if (option == 1) {
            char a[BITS + 1], b[BITS + 1], sum[BITS + 1], checksum[BITS + 1];
            printf("Enter first 4-bit binary number: ");
            scanf("%s", a);
            printf("Enter second 4-bit binary number: ");
            scanf("%s", b);
            addBinary(a, b, sum);
            printf("Binary Sum: %s\n", sum);

            getChecksum(sum, checksum);
            printf("Checksum (1's complement): %s\n", checksum);

            printf("Encoded Message Sent: %s %s %s\n", a, b, checksum);

        } else if (option == 2) {
            char a[BITS + 1], b[BITS + 1], checksum[BITS + 1], temp[BITS + 1];
            printf("Enter received first 4-bit binary number: ");
            scanf("%s", a);
            printf("Enter received second 4-bit binary number: ");
            scanf("%s", b);
            printf("Enter received checksum: ");
            scanf("%s", checksum);
            addBinary(a, b, temp);
            addBinary(temp, checksum, temp);  // Add all three
            if (strcmp(temp, "1111") == 0) {
                printf("No error. Data is correct.\n");
            } else {
                printf("Error detected in received data.\n");
            }

        } else if (option == 3) {
            printf("Program Ended.\n");
            break;
        } else {
            printf("Invalid option. Try again.\n");
        }
    }
    return 0;
}
