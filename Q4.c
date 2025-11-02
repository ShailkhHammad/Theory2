#include <stdio.h>
int stack[100];

void push(int stack[], int *top, int maxSize) {
    if (*top == maxSize - 1) {
        printf("Stack Overflow! Cannot push more elements.\n");
        return;
    }
    int element;
    printf("Enter element to push: ");
    scanf("%d", &element);
    stack[++(*top)] = element;
    printf("Element %d pushed to stack.\n", element);
}

void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack Underflow! Stack is empty.\n");
        return;
    }
    int element = stack[(*top)--];
    printf("Element %d popped from stack.\n", element);
}

void peek(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Top element is: %d\n", stack[top]);
}

void display(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack elements: ");
    for (int i = 0; i <= top; i++) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}

int main() {
    int top = -1;
    int choice;
    do {
        printf("\nStack Operations Menu:\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEK\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            push(stack, &top, 100);
        } else if (choice == 2) {
            pop(stack, &top);
        } else if (choice == 3) {
            peek(stack, top);
        } else if (choice == 4) {
            display(stack, top);
        } else if (choice == 5) {
            printf("Exiting program.\n");
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);
    return 0;
}
