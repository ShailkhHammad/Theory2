#include <stdio.h>

int bookISBNs[100];
char bookTitles[100][50];
float bookPrices[100];
int bookQuantities[100];
int totalBooks = 0;
int option;

int locateBook(int isbn, int bookISBNs[], int totalBooks) {
    for (int i = 0; i < totalBooks; i++) {
        if (bookISBNs[i] == isbn) {
            return i;
        }
    }
    return -1;
}

void addBook(int bookISBNs[], char bookTitles[][50], float bookPrices[], int bookQuantities[], int *totalBooks) {
    if (*totalBooks >= 100) {
        printf("Inventory full.\n");
        return;
    }

    int newISBN;
    printf("Provide ISBN: ");
    scanf("%d", &newISBN);

    if (locateBook(newISBN, bookISBNs, *totalBooks) != -1) {
        printf("ISBN exists.\n");
        return;
    }

    while (getchar() != '\n');

    bookISBNs[*totalBooks] = newISBN;
    
    printf("Provide title: ");
    fgets(bookTitles[*totalBooks], 50, stdin);
    for (int i = 0; i < 50; i++) {
        if (bookTitles[*totalBooks][i] == '\n') {
            bookTitles[*totalBooks][i] = '\0';
            break;
        }
        if (bookTitles[*totalBooks][i] == '\0') {
            break;
        }
    }
    
    printf("Provide price: ");
    scanf("%f", &bookPrices[*totalBooks]);
    
    printf("Provide quantity: ");
    scanf("%d", &bookQuantities[*totalBooks]);

    (*totalBooks)++;
    printf("Book added.\n");
}

void sellBook(int bookISBNs[], char bookTitles[][50], float bookPrices[], int bookQuantities[], int totalBooks) {
    if (totalBooks == 0) {
        printf("No books available.\n");
        return;
    }

    int isbn, quantity;
    printf("Provide ISBN to sell: ");
    scanf("%d", &isbn);

    int index = locateBook(isbn, bookISBNs, totalBooks);
    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    printf("Provide copies sold: ");
    scanf("%d", &quantity);

    if (quantity > bookQuantities[index]) {
        printf("Not enough stock. Available: %d\n", bookQuantities[index]);
        return;
    }

    bookQuantities[index] -= quantity;
    printf("Sale completed. Remaining: %d\n", bookQuantities[index]);
}

void checkLowStock(int bookISBNs[], char bookTitles[][50], float bookPrices[], int bookQuantities[], int totalBooks) {
    int found = 0;
    printf("\nLow Stock Alert (Qty < 5):\n");
    printf("%-15s %-50s %-10s %-10s\n", "ISBN", "Title", "Price", "Qty");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < totalBooks; i++) {
        if (bookQuantities[i] < 5) {
            printf("%-15d %-50s %-10.2f %-10d\n", bookISBNs[i], bookTitles[i], bookPrices[i], bookQuantities[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("All books have sufficient stock.\n");
    }
}

int main() {
    do {
        printf("\nBook Inventory System\n");
        printf("1. Add Book\n");
        printf("2. Sell Book\n");
        printf("3. Check Low Stock\n");
        printf("4. Quit\n");
        printf("Select option: ");
        scanf("%d", &option);

        if (option == 1) {
            addBook(bookISBNs, bookTitles, bookPrices, bookQuantities, &totalBooks);
        } else if (option == 2) {
            sellBook(bookISBNs, bookTitles, bookPrices, bookQuantities, totalBooks);
        } else if (option == 3) {
            checkLowStock(bookISBNs, bookTitles, bookPrices, bookQuantities, totalBooks);
        } else if (option == 4) {
            printf("Thank you!\n");
        } else {
            printf("Invalid option.\n");
        }
    } while (option != 4);

    return 0;
}

