#include <stdio.h>
#include <string.h>


void reverseString(char str[]) {
    int i, j;
    char temp;
    j = strlen(str) - 1;
    for (i = 0; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void encodeMessage(char message[]) {
    int i;

    reverseString(message);

    for (i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] ^ (1 << 1); 
        message[i] = message[i] ^ (1 << 4); 
    }

    printf("\nEncoded Message: %s\n", message);
}

void decodeMessage(char message[]) {
    int i;

    for (i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] ^ (1 << 1);
        message[i] = message[i] ^ (1 << 4);
    }

    reverseString(message);

    printf("\nDecoded Message: %s\n", message);
}

int main() {
    char message[200];
    int choice;

    while (1) {
        printf("\n====== TCS Secure Communication Tool ======\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                printf("Enter plain text message: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0'; 
                encodeMessage(message);
                break;

            case 2:
                printf("Enter encoded message: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                decodeMessage(message);
                break;

            case 3:
                printf("Exiting program... Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
