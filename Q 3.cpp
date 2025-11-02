#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>

#define ROWS 2
#define COLS 3

int grid[ROWS][COLS] = {
    {3, 1, 4},
    {4, 1, 2}
};

int getBit(int value, int bit) {
    return (value >> bit) & 1;
}

void toggleBit(int *value, int bit) {
    *value ^= 1 << bit;
}

void updateSectorStatus() {
    int r, c, bit, ch;
    char ans;
    again:
    printf("\nEnter row (0-%d): ", ROWS - 1);
    if (scanf("%d", &r) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        goto again;
    }
    printf("Enter column (0-%d): ", COLS - 1);
    if (scanf("%d", &c) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        goto again;
    }
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        printf("Invalid sector.\n");
        goto again;
    }
    printf("\nCurrent Status of Sector [%d][%d]: ", r, c);
    int val = grid[r][c];
    printf("Power: %s | Overload: %s | Maintenance: %s\n",
           getBit(val, 0) ? "ON" : "OFF",
           getBit(val, 1) ? "Overloaded" : "Normal",
           getBit(val, 2) ? "Required" : "No");

    printf("\nSelect which bit to toggle (0=Power, 1=Overload, 2=Maintenance): ");
    scanf("%d", &bit);
    if (bit < 0 || bit > 2) {
        printf("Invalid bit.\n");
        return;
    }
    printf("Change status? (Y/N): ");
    scanf(" %c", &ans);
    if (toupper(ans) == 'Y') {
        toggleBit(&grid[r][c], bit);
        printf("Status updated.\n");
    } else printf("No changes made.\n");
}

void querySectorStatus() {
    int r, c, ch;
    again:
    printf("\nEnter row (0-%d): ", ROWS - 1);
    if (scanf("%d", &r) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        goto again;
    }
    printf("Enter column (0-%d): ", COLS - 1);
    if (scanf("%d", &c) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        goto again;
    }
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        printf("Invalid sector.\n");
        goto again;
    }
    int val = grid[r][c];
    printf("\nSector [%d][%d] Status:\n", r, c);
    printf("Power: %s\n", getBit(val, 0) ? "ON" : "OFF");
    printf("Overload: %s\n", getBit(val, 1) ? "Overloaded" : "Normal");
    printf("Maintenance: %s\n", getBit(val, 2) ? "Required" : "No");
}

void runDiagnostics() {
    int totalOver = 0, totalMaint = 0;
    printf("\n--- System Diagnostic ---\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int val = grid[i][j];
            if (getBit(val, 1)) {
                printf("Sector [%d][%d] Overloaded\n", i, j);
                totalOver++;
            }
            if (getBit(val, 2)) {
                printf("Sector [%d][%d] Requires Maintenance\n", i, j);
                totalMaint++;
            }
        }
    }
    printf("\nTotal Overloaded Sectors: %d", totalOver);
    printf("\nTotal Maintenance Required: %d\n", totalMaint);
}

int main() {
    int choice, c;
    while (true) {
        printf("\n\n--- IESCO Power Grid System ---\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) {
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        switch (choice) {
            case 1: updateSectorStatus(); break;
            case 2: querySectorStatus(); break;
            case 3: runDiagnostics(); break;
            case 4: printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice.\n");
        }
    }
}

