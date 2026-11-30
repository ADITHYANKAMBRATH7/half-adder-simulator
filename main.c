#include "half_adder.h"
#include <stdio.h>

int main(void) {
    /* Initialize ADT states */
    initStack(&undoStack);
    initQueue(&requestQueue);

    printf("\nInitializing Half Adder Simulator and Binary Calculation Subsystem...\n");
    printf("System Status: Ready. Dynamic Memory Allocator Initialized.\n");

    int choice = 0;
    while (choice != 10) {
        displayMainMenu();
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                handleHalfAdderSimulator();
                break;
            case 2:
                handleDisplayTruthTable();
                break;
            case 3:
                handleAddCalculationRequest();
                break;
            case 4:
                handleProcessQueue();
                break;
            case 5:
                displayHistory();
                break;
            case 6:
                handleUndoLastCalculation();
                break;
            case 7:
                searchHistory();
                break;
            case 8:
                displayStack(&undoStack);
                break;
            case 9:
                displayQueue(&requestQueue);
                break;
            case 10:
                printBanner("SYSTEM SHUTDOWN");
                printf("  Cleaning up dynamically allocated Linked List nodes...\n");
                freeHistoryList();
                printf("  Memory cleared. Session successfully terminated. Goodbye!\n");
                break;
            default:
                printf("\n  [ERROR] Invalid menu choice (%d). Please enter a value between 1 and 10.\n", choice);
                break;
        }
    }

    return 0;
}
