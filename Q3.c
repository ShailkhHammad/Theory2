#include <stdio.h>

void update(int grid[5][5], int row, int col, int flag, int set) {
    if (row < 0 || row >= 5 || col < 0 || col >= 5) {
        printf("Invalid coordinates.\n");
        return;
    }
    if (set) {
        grid[row][col] |= (1 << flag);
    } else {
        grid[row][col] &= ~(1 << flag);
    }
    printf("Sector updated.\n");
}

void query(int grid[5][5], int row, int col) {
    if (row < 0 || row >= 5 || col < 0 || col >= 5) {
        printf("Invalid coordinates.\n");
        return;
    }
    int status = grid[row][col];
    printf("Sector (%d, %d) Status:\n", row, col);
    printf("Power Status: %s\n", (status & 1) ? "ON" : "OFF");
    printf("Overload Warning: %s\n", (status & 2) ? "Overloaded" : "Normal");
    printf("Maintenance Required: %s\n", (status & 4) ? "Yes" : "No");
}

void run(int grid[5][5]) {
    int count = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            int status = grid[i][j];
            if ((status & 2) || (status & 4)) {
                count++;
            }
        }
    }
    printf("Total sectors with overload or maintenance issues: %d\n", count);
}

int main() {
    int grid[5][5] = {0};
    int choice;
    do {
        printf("\nPower Grid Monitor\n");
        printf("1. Modify Sector\n");
        printf("2. Check Sector\n");
        printf("3. Perform Diagnostic\n");
        printf("4. Quit\n");
        printf("Choose option: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: {
                int row, col, flag, set;
                printf("Enter row, col, flag (0=Power, 1=Overload, 2=Maintenance), set (1=yes, 0=no): ");
                scanf("%d %d %d %d", &row, &col, &flag, &set);
                update(grid, row, col, flag, set);
                break;
            }
            case 2: {
                int row, col;
                printf("Enter row, col: ");
                scanf("%d %d", &row, &col);
                query(grid, row, col);
                break;
            }
            case 3:
                run(grid);
                break;
            case 4:
                printf("Exiting system.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);
    printf("Exiting system.\n");
    return 0;
}
