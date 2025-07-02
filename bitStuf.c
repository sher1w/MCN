#include <stdio.h>
#include <string.h>

#define MAX 100

void bitStuff() {
    char input[MAX], output[MAX];
    int i, j = 0, count = 0;

    printf("Enter binary message: ");
    scanf("%s", input);

    // Add starting flag
    printf("Stuffed message: FLAG");
    for (i = 0; input[i]; i++) {
        putchar(input[i]);
        if (input[i] == '1') {
            count++;
            if (count == 5) {
                putchar('0');  // Stuffed bit
                count = 0;
            }
        } else count = 0;
    }
    printf("FLAG\n");  // Ending flag
}

void bitDestuff() {
    char input[MAX];
    int i = 4, count = 0;  // Start after 'FLAG'
    printf("Enter stuffed message (with FLAGs): ");
    scanf("%s", input);
  while (input[i]) {
    if (strncmp(&input[i], "FLAG", 4) == 0)
        break; // Stop if FLAG is found
    putchar(input[i]);
    if (input[i] == '1') {
        count++;
        if (count == 5 && input[i + 1] == '0') {
            i++;  // Skip stuffed '0'
            count = 0;
        }
    } else {
        count = 0;
    }
    i++;
} printf("\n");
    }


int main() {
    int ch;
    do {
        printf("\n1. Bit Stuff\n2. Bit Destuff\n3. Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) bitStuff();
        else if (ch == 2) bitDestuff();
    } while (ch != 3);
    return 0;
}
