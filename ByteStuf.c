#include <stdio.h>
#include <string.h>

#define MAX 100
#define FLAG "flag"
#define ESC "esc"

void byteStuffing() {
    char word[MAX], stuffed[MAX * 2] = "";
    int len;
    printf("Enter number of words: ");
    scanf("%d", &len);

    strcat(stuffed, FLAG); // Start flag
    for (int i = 0; i < len; i++) {
        scanf("%s", word);
        if (strcmp(word, FLAG) == 0 || strcmp(word, ESC) == 0)
            strcat(stuffed, " esc");
        strcat(stuffed, " ");
        strcat(stuffed, word);
    }
    strcat(stuffed, " ");
    strcat(stuffed, FLAG); // End flag
    printf("Stuffed Data: %s\n", stuffed);
}

void byteDestuffing() {
    char word[MAX], destuffed[MAX * 2] = "";
    int flagSeen = 0;
    printf("Enter stuffed data:\n");
    while (scanf("%s", word) != EOF) {
        if (strcmp(word, FLAG) == 0) {
            flagSeen++;
            if (flagSeen == 1 || flagSeen == 3) continue;
            if (flagSeen == 2) break; // Already reached end FLAG
        }
        if (strcmp(word, ESC) == 0) {
            scanf("%s", word); // Skip ESC and take next
        }
        strcat(destuffed, word);
        strcat(destuffed, " ");
    }
    printf("Original Data: %s\n", destuffed);
}

int main() {
    int choice;
    while (1) {
        printf("\nByte Stuffing Menu:\n1. Sender\n2. Receiver\n3. Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1)
            byteStuffing();
        else if (choice == 2)
            byteDestuffing();
        else if (choice == 3)
            break;
        else
            printf("Invalid choice!\n");
    }
    return 0;
}
