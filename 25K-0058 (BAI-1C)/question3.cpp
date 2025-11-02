#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3



void updateSectorStatus(int grid[ROWS][COLS], int row, int col, int bit, int value) {
    if (row >= ROWS || col >= COLS || bit > 2 || bit < 0) {
        printf("Invalid input!\n");
        return;
    }

    if (value == 1)
        grid[row][col] |= (1 << bit);   
    else
        grid[row][col] &= ~(1 << bit);  

    printf("Sector [%d][%d] updated successfully.\n", row, col);
}

void querySectorStatus(int grid[ROWS][COLS], int row, int col) {
    if (row >= ROWS || col >= COLS) {
        printf("Invalid coordinates!\n");
        return;
    }

    int status = grid[row][col];
    printf("\nSector [%d][%d] Status Report:\n", row, col);
    printf("Power: %s\n", (status & 1) ? "ON" : "OFF");
    printf("Overload: %s\n", (status & 2) ? "YES" : "NO");
    printf("Maintenance: %s\n", (status & 4) ? "REQUIRED" : "NO");
}

void runDiagnostic(int grid[ROWS][COLS]) {
    int overloadCount = 0, maintenanceCount = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] & (1 << 1)) overloadCount++;
            if (grid[i][j] & (1 << 2)) maintenanceCount++;
        }
    }

    printf("\n--- System Diagnostic ---\n");
    printf("Total Overloaded Sectors: %d\n", overloadCount);
    printf("Total Maintenance Required: %d\n", maintenanceCount);
}

int main() {
    int grid[ROWS][COLS] = {0};  // All bits initially 0
    int choice, row, col, bit, value;

    while (1) {
        printf("\n--- IESCO Power Grid Monitoring ---\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter sector coordinates (row col): ");
                scanf("%d %d", &row, &col);
                printf("Enter flag to modify (0=Power, 1=Overload, 2=Maintenance): ");
                scanf("%d", &bit);
                printf("Enter value (1=Set, 0=Clear): ");
                scanf("%d", &value);
                updateSectorStatus(grid, row, col, bit, value);
                break;

            case 2:
                printf("Enter sector coordinates (row col): ");
                scanf("%d %d", &row, &col);
                querySectorStatus(grid, row, col);
                break;

            case 3:
                runDiagnostic(grid);
                break;

            case 4:
                printf("Ended program\n");
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
