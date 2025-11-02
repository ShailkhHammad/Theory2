#include <stdio.h>
#include <string.h>

char customerName[100];
char customerCNIC[20];
int productCodes[4] = {1, 2, 3, 4};
int stockQuantities[4] = {50, 10, 20, 8};
float itemPrices[4] = {100, 200, 300, 150};
int cartProductCodes[100];
int cartItemQuantities[100];
int cartItemCount = 0;
int hasCustomerInfo = 0;

void enterCustomerDetails() {
    printf("Provide your full name: ");
    fgets(customerName, 100, stdin);
    for (int i = 0; i < 100; i++) {
        if (customerName[i] == '\n') {
            customerName[i] = '\0';
            break;
        }
        if (customerName[i] == '\0') {
            break;
        }
    }
    printf("Provide your CNIC: ");
    fgets(customerCNIC, 20, stdin);
    for (int i = 0; i < 20; i++) {
        if (customerCNIC[i] == '\n') {
            customerCNIC[i] = '\0';
            break;
        }
        if (customerCNIC[i] == '\0') {
            break;
        }
    }
    hasCustomerInfo = 1;
    printf("Details recorded.\n");
}           
        
void showStock() {
    printf("\nAvailable Stock:\n");
    printf("Code\tStock Qty\tUnit Price\n");
    for (int i = 0; i < 4; i++) {
        printf("%d\t%d\t\t%.2f\n", productCodes[i], stockQuantities[i], itemPrices[i]);
    }
}

void addProductToCart() {
    if (!hasCustomerInfo) {
        printf("Enter customer details first.\n");
        return;
    }
    int code, qty;
    printf("Input product code: ");
    scanf("%d", &code);
    int index = -1;
    for (int i = 0; i < 4; i++) {
        if (productCodes[i] == code) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Code not found.\n");
        return;
    }
    printf("Input quantity: ");
    scanf("%d", &qty);
    if (qty > stockQuantities[index]) {
        printf("Insufficient stock. Available: %d\n", stockQuantities[index]);
        return;
    }
    cartProductCodes[cartItemCount] = code;
    cartItemQuantities[cartItemCount] = qty;
    cartItemCount++;
    stockQuantities[index] -= qty;
    printf("Added to cart.\n");
}

void showCartSummary() {
    if (cartItemCount == 0) {
        printf("Cart is empty.\n");
        return;
    }
    float total = 0;
    printf("\nCart Contents:\n");
    printf("Code\tQty\tPrice\tSubtotal\n");
    for (int i = 0; i < cartItemCount; i++) {
        int code = cartProductCodes[i];
        int qty = cartItemQuantities[i];
        float price = 0;
        for (int j = 0; j < 4; j++) {
            if (productCodes[j] == code) {
                price = itemPrices[j];
                break;
            }
        }
        float itemTotal = qty * price;
        total += itemTotal;
        printf("%d\t%d\t%.2f\t%.2f\n", code, qty, price, itemTotal);
    }
    printf("Cart Total: %.2f\n", total);
}

void generateReceipt() {
    if (!hasCustomerInfo) {
        printf("Enter customer details first.\n");
        return;
    }
    if (cartItemCount == 0) {
        printf("Cart is empty.\n");
        return;
    }
    float total = 0;
    for (int i = 0; i < cartItemCount; i++) {
        int code = cartProductCodes[i];
        int qty = cartItemQuantities[i];
        for (int j = 0; j < 4; j++) {
            if (productCodes[j] == code) {
                total += qty * itemPrices[j];
                break;
            }
        }
    }
    printf("\nReceipt\n");
    printf("Name: %s\n", customerName);
    printf("CNIC: %s\n", customerCNIC);
    printf("Purchased Items:\n");
    printf("Code\tQty\tPrice\tSubtotal\n");
    for (int i = 0; i < cartItemCount; i++) {
        int code = cartProductCodes[i];
        int qty = cartItemQuantities[i];
        float price = 0;
        for (int j = 0; j < 4; j++) {
            if (productCodes[j] == code) {
                price = itemPrices[j];
                break;
            }
        }
        float itemTotal = qty * price;
        printf("%d\t%d\t%.2f\t%.2f\n", code, qty, price, itemTotal);
    }
    printf("Total Amount: %.2f\n", total);
    char promo[20];
    printf("Promo code? ('Eid2025' for 25%% off, else 'none'): ");
    scanf("%s", promo);
    if (strcmp(promo, "Eid2025") == 0) {
        float discount = total * 0.25;
        float final = total - discount;
        printf("Discount: %.2f\n", discount);
        printf("Final Amount: %.2f\n", final);
    } else {
        printf("No discount.\n");
        printf("Final Amount: %.2f\n", total);
    }
    cartItemCount = 0;
}

int main() {
    int choice;
    do {
        printf("\nStore Inventory System\n");
        printf("1. Provide Customer Details\n");
        printf("2. View Stock\n");
        printf("3. Add Product to Cart\n");
        printf("4. View Cart Total\n");
        printf("5. Generate Invoice\n");
        printf("6. Quit\n");
        printf("Select option: ");
        scanf("%d", &choice);
        while (getchar() != '\n');
        if (choice == 1) {
            enterCustomerDetails();
        } else if (choice == 2) {
            showStock();
        } else if (choice == 3) {
            addProductToCart();
        } else if (choice == 4) {
            showCartSummary();
        } else if (choice == 5) {
            generateReceipt();
        } else if (choice == 6) {
            printf("Thank you!\n");
        } else {
            printf("Invalid option.\n");
        }
    } while (choice != 6);
    return 0;
}
