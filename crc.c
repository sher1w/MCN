#include <stdio.h>
#include <string.h>
#define MAX 100

// XOR operation between two binary strings
void xor(char *a, char *b, int len) {
    for (int i = 0; i < len; i++) {
        a[i] = (a[i] == b[i]) ? '0' : '1';
        }
}

// CRC Division
void crc(char data[], char generator[], char remainder[]) {
    int dataLen = strlen(data);
    int genLen = strlen(generator);
    char temp[MAX];
    // Copy initial bits for division
    for (int i = 0; i < genLen; i++)
        temp[i] = data[i];
    for (int i = 0; i <= dataLen - genLen; i++) {
        // If first bit is 1, do XOR with generator
        if (temp[0] == '1') {
            xor(temp, generator, genLen);
        }
        // Shift left and bring next bit down
        if (i + genLen < dataLen) { 
            for (int j = 0; j < genLen - 1; j++)
                temp[j] = temp[j + 1];
            temp[genLen - 1] = data[i + genLen];
        }
    }
    // Remaining bits are the remainder
    strncpy(remainder, temp + 1, genLen - 1);   // strncpy(destination, source, n);
//It copies at most n characters from the string source to the string destination.
    remainder[genLen - 1] = '\0';
}

int main() {
    char data[MAX], generator[MAX], transmitted[MAX], remainder[MAX], received[MAX];
    int choice;
    while (1) {
        printf("\n1. Transmit\n2. Receive\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter data (binary): ");
            scanf("%s", data);
            printf("Enter generator: ");
            scanf("%s", generator);
            strcpy(transmitted, data);
            for (int i = 0; i < strlen(generator) - 1; i++)
                strcat(transmitted, "0");
            crc(transmitted, generator, remainder);
            printf("CRC: %s\n", remainder);
            strcat(data, remainder);
            printf("Final data to send: %s\n", data);
        }
        else if (choice == 2) {
            printf("Enter received data: ");
            scanf("%s", received);
            printf("Enter generator: ");
            scanf("%s", generator);
            crc(received, generator, remainder);
            if (strchr(remainder, '1') == NULL)
          //  “If there is no '1' in the remainder string, then remainders is 0 nah ”
          //  strchr(string, character)
          //strchr  searches for the first occurrence of a character in a string.
                printf("✅ No error in received data.\n");
            else
                printf("❌ Error detected in received data.\n");
        }
        else if (choice == 3) {
            break;
        }
        else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}
