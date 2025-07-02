#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX 100
void transmitter() {
    char data[MAX];
    int size, len;
    printf("Enter data: ");
    scanf("%s", data);
    printf("Enter frame size (>1): ");
    scanf("%d", &size);
    len = strlen(data);
    printf("Framed data: ");
    for (int i = 0; i < len; i += size) {
        int count = (len - i < size) ? (len - i) : size;
        printf("%d", count + 1);
        for (int j = 0; j < count; j++)
            printf("%c", data[i + j]);
    }
    printf("\n");
}

void receiver() {
    char frame[MAX], output[MAX];
    int i = 0, j = 0;
    printf("Enter framed data: ");
    scanf("%s", frame);
    while (i < strlen(frame)) {
        int count = frame[i++] - '0';
        for (int k = 1; k < count; k++)
            output[j++] = frame[i++];
    }
    output[j] = '\0';
    printf("Original data: %s\n", output);
}

int main() {
    int choice;
    while (1) {
        printf("\n1. Transmit\n2. Receive\n3. Exit\nChoose: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: transmitter(); break;
            case 2: receiver(); break;
            case 3: exit(0);
            default: printf("Invalid!\n");
        }
    }
}
