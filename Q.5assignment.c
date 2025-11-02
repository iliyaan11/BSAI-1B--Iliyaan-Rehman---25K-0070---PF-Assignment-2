#include <stdio.h>
#include <string.h>

#define MAX_LEN 500

void encodeMessage(char message[]);
void decodeMessage(char message[]);
void toggleBits(char *ch);
void reverseString(char str[]);

int main() {
    char message[MAX_LEN];
    int choice;

    do {
        printf("\n=== TCS Secure Messaging System ===\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1:
                printf("\nEnter message to encode: ");
                fgets(message, MAX_LEN, stdin);
                message[strcspn(message, "\n")] = '\0'; // remove newline
                encodeMessage(message);
                break;

            case 2:
                printf("\nEnter message to decode: ");
                fgets(message, MAX_LEN, stdin);
                message[strcspn(message, "\n")] = '\0';
                decodeMessage(message);
                break;

            case 3:
                printf("Exiting system. Stay secure!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 3);

    return 0;
}

// Toggle the 2nd and 5th bits (bit positions 1 and 4)
void toggleBits(char *ch) {
    *ch = *ch ^ (1 << 1); // toggle 2nd bit
    *ch = *ch ^ (1 << 4); // toggle 5th bit
}

// Reverse the entire string
void reverseString(char str[]) {
    int len = strlen(str);
    int i;
    for (i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Encode message: Reverse + Bit toggle
void encodeMessage(char message[]) {
    int i;
    reverseString(message);

    for (i = 0; message[i] != '\0'; i++) {
        toggleBits(&message[i]);
    }

    printf("\nEncoded message:\n%s\n", message);
}

// Decode message: Bit untoggle + Reverse
void decodeMessage(char message[]) {
    int i;
    for (i = 0; message[i] != '\0'; i++) {
        toggleBits(&message[i]); // toggling again restores original bits
    }

    reverseString(message);

    printf("\nDecoded message:\n%s\n", message);
}

