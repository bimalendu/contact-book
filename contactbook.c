#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char phone[15];
} Contact;

int main() {
    int capacity = 2; // Start small to test reallocation
    int count = 0;
    
    // 1. Allocate initial memory
    Contact *book = malloc(capacity * sizeof(Contact));
    if (book == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    int choice;
    do {
        printf("\n--- Dynamic Contact Book (%d/%d used) ---\n", count, capacity);
        printf("1. Add Contact\n");
        printf("2. Display All Contacts\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            // Check if array is full and needs expanding
            if (count == capacity) {
                capacity *= 2; // Double the capacity
                Contact *temp = realloc(book, capacity * sizeof(Contact));
                if (temp == NULL) {
                    printf("Failed to expand memory!\n");
                    continue;
                }
                book = temp;
                printf(" Memory expanded to hold %d contacts!\n", capacity);
            }

            // Get contact details
            printf("Enter name: ");
            scanf("%s", book[count].name);
            printf("Enter phone: ");
            scanf("%s", book[count].phone);
            count++;
            printf("Contact added successfully!\n");

        } else if (choice == 2) {
            if (count == 0) {
                printf("No contacts saved yet.\n");
            } else {
                printf("\n--- Contact List ---\n");
                for (int i = 0; i < count; i++) {
                    printf("%d. %s - %s\n", i + 1, book[i].name, book[i].phone);
                }
            }
        }
    } while (choice != 3);

    // 2. Clean up memory before exiting
    free(book);
    book = NULL;
    printf("Memory freed. Goodbye!\n");

    return 0;
}
