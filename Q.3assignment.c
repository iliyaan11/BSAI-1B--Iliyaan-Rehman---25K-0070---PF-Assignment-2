#include <stdio.h>

#define ROWS 5
#define COLS 5

// Bit positions for different flags
#define POWER_ON 0           // Bit 0
#define OVERLOAD 1           // Bit 1
#define MAINTENANCE 2        // Bit 2

// Function declarations
void updateSector(int grid[ROWS][COLS]);
void querySector(int grid[ROWS][COLS]);
void runDiagnostic(int grid[ROWS][COLS]);
void printStatus(int status);
void printGrid(int grid[ROWS][COLS]);

int main() {
    int grid[ROWS][COLS] = {0};
    int choice;

    do {
        printf("\n=== IESCO Power Grid Monitoring System ===\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Display Grid (for debugging)\n");
        printf("5. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSector(grid);
                break;
            case 2:
                querySector(grid);
                break;
            case 3:
                runDiagnostic(grid);
                break;
            case 4:
                printGrid(grid);
                break;
            case 5:
                printf("Exiting system...\n");
                break;
            default:
                printf("Invalid option.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function to update sector status
void updateSector(int grid[ROWS][COLS]) {
    int r, c, flag, action;
    printf("Enter sector coordinates (row col): ");
    scanf("%d %d", &r, &c);

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        printf("Invalid coordinates.\n");
        return;
    }

    printf("Choose flag to modify:\n");
    printf("0 - Power Status\n1 - Overload Warning\n2 - Maintenance Required\n");
    scanf("%d", &flag);

    if (flag < 0 || flag > 2) {
        printf("Invalid flag.\n");
        return;
    }

    printf("Enter action (1 = Set, 0 = Clear): ");
    scanf("%d", &action);

    if (action == 1)
        grid[r][c] |= (1 << flag);   // Set bit
    else
        grid[r][c] &= ~(1 << flag);  // Clear bit

    printf("Sector (%d, %d) updated successfully.\n", r, c);
}

// Function to query a sector's status
void querySector(int grid[ROWS][COLS]) {
    int r, c;
    printf("Enter sector coordinates (row col): ");
    scanf("%d %d", &r, &c);

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        printf("Invalid coordinates.\n");
        return;
    }

    int status = grid[r][c];
    printf("\nSector (%d, %d) Status Code: %d (Binary: %03d)\n", r, c, status, status);
    printStatus(status);
}

// Function to print human-readable status
void printStatus(int status) {
    printf("Power: %s\n", (status & (1 << POWER_ON)) ? "ON" : "OFF");
    printf("Overload: %s\n", (status & (1 << OVERLOAD)) ? "YES" : "NO");
    printf("Maintenance Required: %s\n", (status & (1 << MAINTENANCE)) ? "YES" : "NO");
}

// Function to run diagnostic across grid
void runDiagnostic(int grid[ROWS][COLS]) {
    int r, c;
    int overloadCount = 0, maintenanceCount = 0;

    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (grid[r][c] & (1 << OVERLOAD))
                overloadCount++;
            if (grid[r][c] & (1 << MAINTENANCE))
                maintenanceCount++;
        }
    }

    printf("\n=== System Diagnostic ===\n");
    printf("Total overloaded sectors: %d\n", overloadCount);
    printf("Total sectors needing maintenance: %d\n", maintenanceCount);
}

// Optional: Display entire grid (for debugging)
void printGrid(int grid[ROWS][COLS]) {
    int r, c;
    printf("\n--- Grid Status Table ---\n");
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            printf("%2d ", grid[r][c]);
        }
        printf("\n");
    }
}

