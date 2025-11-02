#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void encode(char msg[]);
void decode(char msg[]);

int main() {
    char msg[1024];
    int choice;

    while (1) {
        printf("\n--- MESSAGE ENCODER / DECODER ---\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input. Try again.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();
        switch (choice) {
            case 1:
                printf("\nEnter message to encode: ");
                fgets(msg, sizeof(msg), stdin);
                msg[strcspn(msg, "\n")] = 0;
                encode(msg);
                break;
            case 2:
                printf("\nEnter message to decode: ");
                fgets(msg, sizeof(msg), stdin);
                msg[strcspn(msg, "\n")] = 0;
                decode(msg);
                break;
            case 3:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("\nInvalid choice. Try again.\n");
        }
    }
}

void encode(char msg[]) {
    int len = strlen(msg);
    char rev[len + 1];
    for (int i = 0; i < len; i++)
        rev[i] = msg[len - i - 1];
    rev[len] = '\0';

    for (int i = 0; i < len; i++) {
        unsigned char ch = rev[i];
        ch ^= (1 << 2);
        ch ^= (1 << 5);
        rev[i] = ch;
    }
    printf("\nEncoded Message:\n%s\n", rev);
}

void decode(char msg[]) {
    int len = strlen(msg);
    char temp[len + 1];
    for (int i = 0; i < len; i++) {
        unsigned char ch = msg[i];
        ch ^= (1 << 2);
        ch ^= (1 << 5);
        temp[i] = ch;
    }
    temp[len] = '\0';

    char final[len + 1];
    for (int i = 0; i < len; i++)
        final[i] = temp[len - i - 1];
    final[len] = '\0';

    printf("\nDecoded Message:\n%s\n", final);
}

