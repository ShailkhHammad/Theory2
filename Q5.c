#include <stdio.h>

void encode(char msg[]) {
    for (int i = 0; msg[i] != '\0'; i++) {
        if ((msg[i] >= 'A' && msg[i] <= 'Z') || (msg[i] >= 'a' && msg[i] <= 'z')) {
            char base = (msg[i] >= 'A' && msg[i] <= 'Z') ? 'A' : 'a';
            msg[i] = (msg[i] - base + 3) % 26 + base;
        }
    }
}

void decode(char msg[]) {
    for (int i = 0; msg[i] != '\0'; i++) {
        if ((msg[i] >= 'A' && msg[i] <= 'Z') || (msg[i] >= 'a' && msg[i] <= 'z')) {
            char base = (msg[i] >= 'A' && msg[i] <= 'Z') ? 'A' : 'a';
            msg[i] = (msg[i] - base - 3 + 26) % 26 + base;
        }
    }
}

int main() {
    int choice;
    char msg[1000];
    do {
        printf("1. Encode message\n");
        printf("2. Decode message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();
        if (choice == 1 || choice == 2) {
            printf("Enter the msg: ");
            fgets(msg, 1000, stdin);
            for (int i = 0; i < 1000; i++) {
                if (msg[i] == '\n') {
                    msg[i] = '\0';
                    break;
                }
                if (msg[i] == '\0') {
                    break;
                }
            }
            if (choice == 1) {
                encode(msg);
                printf("Encoded msg: %s\n", msg);
            } else {
                decode(msg);
                printf("Decoded msg: %s\n", msg);
            }
        } else if (choice != 3) {
            printf("Invalid choice. Please try again.\n");
        }
    }while (choice != 3);
    printf("Exiting program.\n");
    return 0;
}
