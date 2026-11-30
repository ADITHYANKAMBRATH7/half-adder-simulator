#include "half_adder.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Global State */
static HistoryNode* historyHead = NULL;
static CalculationStack undoStack;
static CalculationQueue requestQueue;
static int globalCalculationCounter = 1000;
static int globalRequestCounter = 1;

/* Truth table static array */
static const TruthTableEntry TRUTH_TABLE[TRUTH_TABLE_ROWS] = {
    {0, 0, 0, 0, "0 XOR 0 = 0, 0 AND 0 = 0", "No active inputs. Sum = 0, Carry = 0"},
    {0, 1, 1, 0, "0 XOR 1 = 1, 0 AND 1 = 0", "Input B is high. Sum = 1, Carry = 0"},
    {1, 0, 1, 0, "1 XOR 0 = 1, 1 AND 0 = 0", "Input A is high. Sum = 1, Carry = 0"},
    {1, 1, 0, 1, "1 XOR 1 = 0, 1 AND 1 = 1", "Both inputs high. Binary 1 + 1 = 10_2 (Sum=0, Carry=1)"}
};

/* ============================================================================
 * DIGITAL LOGIC
 * ============================================================================
 */

int computeXOR(int a, int b) {
    return (!a && b) || (a && !b) ? 1 : 0;
}

int computeAND(int a, int b) {
    return (a && b) ? 1 : 0;
}

void simulateHalfAdder(int a, int b, int* sum, int* carry, char* explanation) {
    *sum = computeXOR(a, b);
    *carry = computeAND(a, b);

    if (a == 0 && b == 0) {
        snprintf(explanation, 64, "0 XOR 0 -> Sum 0 | 0 AND 0 -> Carry 0");
    } else if (a == 0 && b == 1) {
        snprintf(explanation, 64, "0 XOR 1 -> Sum 1 | 0 AND 1 -> Carry 0");
    } else if (a == 1 && b == 0) {
        snprintf(explanation, 64, "1 XOR 0 -> Sum 1 | 1 AND 0 -> Carry 0");
    } else {
        snprintf(explanation, 64, "1 XOR 1 -> Sum 0 | 1 AND 1 -> Carry 1 (Overflow bit)");
    }
}

/* ============================================================================
 * STACK OPERATIONS
 * ============================================================================
 */

void initStack(CalculationStack* s) {
    s->top = -1;
}

bool isStackEmpty(const CalculationStack* s) {
    return s->top == -1;
}

bool isStackFull(const CalculationStack* s) {
    return s->top == MAX_STACK_SIZE - 1;
}

bool pushStack(CalculationStack* s, CalculationRecord record) {
    if (isStackFull(s)) {
        printf("[STACK OVERFLOW] Cannot push calculation ID %d to undo stack.\n", record.id);
        return false;
    }
    s->items[++(s->top)] = record;
    return true;
}

bool popStack(CalculationStack* s, CalculationRecord* poppedRecord) {
    if (isStackEmpty(s)) {
        return false;
    }
    *poppedRecord = s->items[(s->top)--];
    return true;
}

void displayStack(const CalculationStack* s) {
    printBanner("UNDO STACK STATUS (LIFO - MOST RECENT ON TOP)");
    if (isStackEmpty(s)) {
        printf("  Stack is currently EMPTY. No operations available to undo.\n");
        return;
    }

    printf("  Stack Capacity: %d | Current Elements: %d | Top Index: %d\n\n",
           MAX_STACK_SIZE, s->top + 1, s->top);
    printf("  +---------+-------+-------+-----+-------+---------+------------------------------+\n");
    printf("  | POS     | ID    | IN(A) | IN(B)| SUM | CARRY | SOURCE  | LOGIC OPERATION              |\n");
    printf("  +---------+-------+-------+-----+-------+---------+------------------------------+\n");

    for (int i = s->top; i >= 0; i--) {
        const CalculationRecord* r = &s->items[i];
        const char* tag = (i == s->top) ? "[TOP]" : "     ";
        printf("  | %-7s | #%-4d |   %d   |  %d  |  %d  |   %d   | %-7s | %-28s |\n",
               tag, r->id, r->inputA, r->inputB, r->sum, r->carry, r->source, r->logicDesc);
    }
    printf("  +---------+-------+-------+-----+-------+---------+------------------------------+\n");
}

/* ============================================================================
 * QUEUE OPERATIONS
 * ============================================================================
 */

void initQueue(CalculationQueue* q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

bool isQueueEmpty(const CalculationQueue* q) {
    return q->count == 0;
}

bool isQueueFull(const CalculationQueue* q) {
    return q->count == MAX_QUEUE_SIZE;
}

bool enqueue(CalculationQueue* q, int a, int b, int reqId) {
    if (isQueueFull(q)) {
        printf("[QUEUE OVERFLOW] Queue is full! Max batch size is %d.\n", MAX_QUEUE_SIZE);
        return false;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->inputA[q->rear] = a;
    q->inputB[q->rear] = b;
    q->requestID[q->rear] = reqId;
    q->count++;
    return true;
}

bool dequeue(CalculationQueue* q, int* a, int* b, int* reqId) {
    if (isQueueEmpty(q)) {
        return false;
    }
    *a = q->inputA[q->front];
    *b = q->inputB[q->front];
    *reqId = q->requestID[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    q->count--;
    return true;
}

void displayQueue(const CalculationQueue* q) {
    printBanner("PENDING CALCULATION QUEUE (FIFO - FIRST IN FIRST OUT)");
    if (isQueueEmpty(q)) {
        printf("  Queue is currently EMPTY. No pending calculation requests.\n");
        return;
    }

    printf("  Queue Capacity: %d | Pending Requests: %d | Front: %d | Rear: %d\n\n",
           MAX_QUEUE_SIZE, q->count, q->front, q->rear);
    printf("  +---------+------------+-----------+-----------+------------------------+\n");
    printf("  | QUEUE   | REQUEST ID | INPUT (A) | INPUT (B) | STATUS                 |\n");
    printf("  +---------+------------+-----------+-----------+------------------------+\n");

    int idx = q->front;
    for (int i = 0; i < q->count; i++) {
        const char* pos = (i == 0) ? "[FRONT]" : ((i == q->count - 1) ? "[REAR]" : "      ");
        printf("  | %-7s | REQ-%04d   |     %d     |     %d     | Waiting for processing |\n",
               pos, q->requestID[idx], q->inputA[idx], q->inputB[idx]);
        idx = (idx + 1) % MAX_QUEUE_SIZE;
    }
    printf("  +---------+------------+-----------+-----------+------------------------+\n");
}

/* ============================================================================
 * LINKED LIST OPERATIONS
 * ============================================================================
 */

void insertHistory(CalculationRecord record) {
    HistoryNode* newNode = (HistoryNode*)malloc(sizeof(HistoryNode));
    if (!newNode) {
        printf("[MEMORY ERROR] Heap allocation failed for calculation record.\n");
        return;
    }
    newNode->data = record;
    newNode->next = NULL;

    if (historyHead == NULL) {
        historyHead = newNode;
    } else {
        HistoryNode* current = historyHead;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

bool deleteHistoryById(int id) {
    if (historyHead == NULL) {
        return false;
    }

    HistoryNode* current = historyHead;
    HistoryNode* prev = NULL;

    while (current != NULL && current->data.id != id) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        return false;
    }

    if (prev == NULL) {
        historyHead = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
    return true;
}

void displayHistory(void) {
    printBanner("PERMANENT SESSION CALCULATION HISTORY (SINGLY LINKED LIST)");
    if (historyHead == NULL) {
        printf("  Session history is currently EMPTY. Perform or process calculations first.\n");
        return;
    }

    printf("  +-------+-------+-------+-----+-------+---------+------------------------------------------------+\n");
    printf("  | ID    | IN(A) | IN(B)| SUM | CARRY | SOURCE  | LOGIC OPERATION                                |\n");
    printf("  +-------+-------+-------+-----+-------+---------+------------------------------------------------+\n");

    HistoryNode* curr = historyHead;
    int count = 0;
    while (curr != NULL) {
        CalculationRecord* r = &(curr->data);
        printf("  | #%-4d |   %d   |  %d  |  %d  |   %d   | %-7s | %-46s |\n",
               r->id, r->inputA, r->inputB, r->sum, r->carry, r->source, r->logicDesc);
        curr = curr->next;
        count++;
    }
    printf("  +-------+-------+-------+-----+-------+---------+------------------------------------------------+\n");
    printf("  Total records logged in linked list: %d\n", count);
}

void searchHistory(void) {
    printBanner("SEARCH CALCULATION HISTORY");
    if (historyHead == NULL) {
        printf("  History list is empty. Nothing to search.\n");
        return;
    }

    printf("  Search Criteria:\n");
    printf("  1. Search by Calculation Record ID\n");
    printf("  2. Search by Binary Inputs (A and B)\n");
    printf("  3. Search by Result (Sum and Carry)\n");
    printf("  Enter choice (1-3): ");

    int choice;
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("  Invalid input choice.\n");
        return;
    }
    clearInputBuffer();

    int foundCount = 0;
    HistoryNode* curr = historyHead;

    if (choice == 1) {
        int searchId;
        printf("  Enter Calculation ID to search (e.g. 1001): ");
        if (scanf("%d", &searchId) != 1) {
            clearInputBuffer();
            printf("  Invalid ID format.\n");
            return;
        }
        clearInputBuffer();

        printf("\n  [SEARCH RESULTS FOR ID #%d]\n", searchId);
        while (curr != NULL) {
            if (curr->data.id == searchId) {
                CalculationRecord* r = &(curr->data);
                printf("  -> FOUND RECORD:\n");
                printf("     - Record ID : #%d\n", r->id);
                printf("     - Input A   : %d\n", r->inputA);
                printf("     - Input B   : %d\n", r->inputB);
                printf("     - Sum (XOR) : %d\n", r->sum);
                printf("     - Carry(AND): %d\n", r->carry);
                printf("     - Logic     : %s\n", r->logicDesc);
                printf("     - Source    : %s\n", r->source);
                foundCount++;
                break;
            }
            curr = curr->next;
        }
    } else if (choice == 2) {
        int targetA = getBinaryInput("Enter Target Input A (0 or 1): ");
        int targetB = getBinaryInput("Enter Target Input B (0 or 1): ");

        printf("\n  [SEARCH RESULTS FOR INPUTS A=%d, B=%d]\n", targetA, targetB);
        while (curr != NULL) {
            if (curr->data.inputA == targetA && curr->data.inputB == targetB) {
                printf("  -> ID #%d | Sum=%d | Carry=%d | Source=%s | %s\n",
                       curr->data.id, curr->data.sum, curr->data.carry,
                       curr->data.source, curr->data.logicDesc);
                foundCount++;
            }
            curr = curr->next;
        }
    } else if (choice == 3) {
        int targetSum = getBinaryInput("Enter Target Sum (0 or 1): ");
        int targetCarry = getBinaryInput("Enter Target Carry (0 or 1): ");

        printf("\n  [SEARCH RESULTS FOR SUM=%d, CARRY=%d]\n", targetSum, targetCarry);
        while (curr != NULL) {
            if (curr->data.sum == targetSum && curr->data.carry == targetCarry) {
                printf("  -> ID #%d | Inputs=(%d, %d) | Source=%s | %s\n",
                       curr->data.id, curr->data.inputA, curr->data.inputB,
                       curr->data.source, curr->data.logicDesc);
                foundCount++;
            }
            curr = curr->next;
        }
    } else {
        printf("  Invalid selection option.\n");
        return;
    }

    if (foundCount == 0) {
        printf("  No matching records found in session history.\n");
    } else {
        printf("  Search completed. %d matching record(s) found.\n", foundCount);
    }
}

void freeHistoryList(void) {
    HistoryNode* curr = historyHead;
    while (curr != NULL) {
        HistoryNode* temp = curr;
        curr = curr->next;
        free(temp);
    }
    historyHead = NULL;
}

/* ============================================================================
 * FEATURE CONTROLLERS
 * ============================================================================
 */

void handleHalfAdderSimulator(void) {
    printBanner("FEATURE 1: HALF ADDER SIMULATOR");
    printf("  Digital Circuit Logic Simulation:\n");
    printf("  * Sum Bit   = A XOR B = (A'B + AB')\n");
    printf("  * Carry Bit = A AND B = (A . B)\n\n");

    int a = getBinaryInput("Enter Binary Input A (0 or 1): ");
    int b = getBinaryInput("Enter Binary Input B (0 or 1): ");

    int sum, carry;
    char explanation[64];
    simulateHalfAdder(a, b, &sum, &carry, explanation);

    CalculationRecord record;
    record.id = ++globalCalculationCounter;
    record.inputA = a;
    record.inputB = b;
    record.sum = sum;
    record.carry = carry;
    strncpy(record.logicDesc, explanation, sizeof(record.logicDesc) - 1);
    record.logicDesc[sizeof(record.logicDesc) - 1] = '\0';
    strncpy(record.source, "DIRECT", sizeof(record.source) - 1);

    pushStack(&undoStack, record);
    insertHistory(record);

    printf("\n  ========================================================\n");
    printf("  CIRCUIT SIMULATION RESULTS (RECORD ID: #%d)\n", record.id);
    printf("  ========================================================\n");
    printf("  Input Bit A (Gate Terminal 1) : %d\n", a);
    printf("  Input Bit B (Gate Terminal 2) : %d\n", b);
    printf("  --------------------------------------------------------\n");
    printf("  XOR Gate Output  -> SUM       : %d\n", sum);
    printf("  AND Gate Output  -> CARRY     : %d\n", carry);
    printf("  Equivalent Binary Addition    : %d + %d = %d%d_2 (Decimal %d)\n",
           a, b, carry, sum, (carry * 2) + sum);
    printf("  Logic Evaluation              : %s\n", explanation);
    printf("  --------------------------------------------------------\n");
    printf("  [STATE UPDATE] Saved to Session Linked List & Pushed to Undo Stack.\n");
    printf("  ========================================================\n");
}

void handleDisplayTruthTable(void) {
    printBanner("FEATURE 2: HALF ADDER TRUTH TABLE & DIGITAL CHARACTERISTICS");
    printf("  Array Data Structure Storage (Fixed 4 Combinations: 2^n for n=2 inputs)\n\n");
    printf("  +-----+-------+-------+-------+---------+--------------------------------+------------------------------------------------+\n");
    printf("  | ROW | IN(A) | IN(B) |  SUM  |  CARRY  | BOOLEAN EXPRESSION             | FUNCTIONAL EXPLANATION                         |\n");
    printf("  +-----+-------+-------+-------+---------+--------------------------------+------------------------------------------------+\n");

    for (int i = 0; i < TRUTH_TABLE_ROWS; i++) {
        printf("  |  %d  |   %d   |   %d   |   %d   |    %d    | %-30s | %-46s |\n",
               i + 1,
               TRUTH_TABLE[i].a,
               TRUTH_TABLE[i].b,
               TRUTH_TABLE[i].sum,
               TRUTH_TABLE[i].carry,
               TRUTH_TABLE[i].expression,
               TRUTH_TABLE[i].explanation);
    }
    printf("  +-----+-------+-------+-------+---------+--------------------------------+------------------------------------------------+\n");
    printf("\n  BOOLEAN DERIVATION:\n");
    printf("  - Sum bit is true (1) when odd number of inputs are high (Exclusive OR).\n");
    printf("  - Carry bit is true (1) when both inputs are simultaneously high (Conjunction AND).\n");
}

void handleAddCalculationRequest(void) {
    printBanner("FEATURE 3: ENQUEUE BINARY CALCULATION REQUEST");
    printf("  Batch processing request will be queued in FIFO order.\n\n");

    if (isQueueFull(&requestQueue)) {
        printf("  [ERROR] Queue is currently FULL (%d items). Process pending items first.\n", MAX_QUEUE_SIZE);
        return;
    }

    int a = getBinaryInput("Enter Binary Input A (0 or 1): ");
    int b = getBinaryInput("Enter Binary Input B (0 or 1): ");
    int reqId = globalRequestCounter++;

    if (enqueue(&requestQueue, a, b, reqId)) {
        printf("\n  [SUCCESS] Request REQ-%04d (Inputs: A=%d, B=%d) queued successfully.\n", reqId, a, b);
        printf("  Current Queue Length: %d pending item(s).\n", requestQueue.count);
    }
}

void handleProcessQueue(void) {
    printBanner("FEATURE 4: PROCESS PENDING CALCULATION QUEUE (FIFO)");
    if (isQueueEmpty(&requestQueue)) {
        printf("  No pending requests in queue to process.\n");
        return;
    }

    printf("  Batch execution starting for %d queued item(s)...\n\n", requestQueue.count);
    printf("  +------------+-------+-------+-----+-------+---------+------------------------------------------------+\n");
    printf("  | REQUEST ID | IN(A) | IN(B)| SUM | CARRY | REC ID  | LOGIC EVALUATION                               |\n");
    printf("  +------------+-------+-------+-----+-------+---------+------------------------------------------------+\n");

    int processedCount = 0;
    while (!isQueueEmpty(&requestQueue)) {
        int a, b, reqId;
        dequeue(&requestQueue, &a, &b, &reqId);

        int sum, carry;
        char explanation[64];
        simulateHalfAdder(a, b, &sum, &carry, explanation);

        CalculationRecord record;
        record.id = ++globalCalculationCounter;
        record.inputA = a;
        record.inputB = b;
        record.sum = sum;
        record.carry = carry;
        strncpy(record.logicDesc, explanation, sizeof(record.logicDesc) - 1);
        record.logicDesc[sizeof(record.logicDesc) - 1] = '\0';
        strncpy(record.source, "QUEUE", sizeof(record.source) - 1);

        pushStack(&undoStack, record);
        insertHistory(record);

        printf("  | REQ-%04d   |   %d   |  %d  |  %d  |   %d   | #%-6d | %-46s |\n",
               reqId, a, b, sum, carry, record.id, explanation);
        processedCount++;
    }
    printf("  +------------+-------+-------+-----+-------+---------+------------------------------------------------+\n");
    printf("\n  [COMPLETED] Successfully processed %d queue request(s).\n", processedCount);
    printf("  All generated records were pushed to Undo Stack and stored in History List.\n");
}

void handleUndoLastCalculation(void) {
    printBanner("FEATURE 6: UNDO LAST CALCULATION (STACK POP & SYNC)");
    if (isStackEmpty(&undoStack)) {
        printf("  [EMPTY STACK] No calculation available to undo.\n");
        return;
    }

    CalculationRecord popped;
    if (popStack(&undoStack, &popped)) {
        bool deleted = deleteHistoryById(popped.id);
        printf("  [UNDO SUCCESSFUL]\n");
        printf("  - Popped Record ID : #%d from Undo Stack (LIFO)\n", popped.id);
        printf("  - Inputs Reverted  : A=%d, B=%d\n", popped.inputA, popped.inputB);
        printf("  - Results Removed  : Sum=%d, Carry=%d\n", popped.sum, popped.carry);
        printf("  - History Sync     : %s\n", deleted ? "Removed from Session Linked List" : "Record not found in list");
        printf("  - Remaining Stack  : %d operation(s) remaining for undo.\n", undoStack.top + 1);
    }
}

/* ============================================================================
 * UTILITIES & VALIDATION
 * ============================================================================
 */

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Discard characters */
    }
}

int getBinaryInput(const char* prompt) {
    int value;
    while (1) {
        printf("  %s", prompt);
        if (scanf("%d", &value) == 1) {
            if (value == 0 || value == 1) {
                clearInputBuffer();
                return value;
            }
            printf("  [INVALID INPUT] Only binary digits (0 or 1) are permitted. Please re-enter.\n");
        } else {
            printf("  [INVALID INPUT] Non-integer detected. Only enter 0 or 1.\n");
        }
        clearInputBuffer();
    }
}

int getMenuChoice(void) {
    int choice;
    printf("  Select an Option [1 - 10]: ");
    if (scanf("%d", &choice) == 1) {
        clearInputBuffer();
        return choice;
    }
    clearInputBuffer();
    return -1;
}

void printDivider(char ch, int length) {
    for (int i = 0; i < length; i++) {
        putchar(ch);
    }
    putchar('\n');
}

void printBanner(const char* title) {
    printf("\n");
    printDivider('=', 80);
    printf("  %s\n", title);
    printDivider('=', 80);
}

void displayMainMenu(void) {
    printf("\n");
    printDivider('*', 80);
    printf("  HALF ADDER SIMULATOR & BINARY CALCULATION MANAGEMENT SYSTEM\n");
    printf("  Integrating: Digital Electronics | Data Structures (C) | Software Engg.\n");
    printDivider('*', 80);
    printf("  1.  Half Adder Simulator          [Direct Simulation & Auto-Log]\n");
    printf("  2.  Display Truth Table           [Static Array Data Structure]\n");
    printf("  3.  Add Calculation Request       [Enqueue to Batch Queue]\n");
    printf("  4.  Process Queue                 [FIFO Processing -> Stack & List]\n");
    printf("  5.  View Calculation History      [Traverse Singly Linked List]\n");
    printf("  6.  Undo Last Calculation         [Stack POP & History Sync]\n");
    printf("  7.  Search Calculation History    [Search Linked List by ID/Inputs/Outputs]\n");
    printf("  8.  Display Stack Status          [Inspect Undo LIFO Stack]\n");
    printf("  9.  Display Queue Status          [Inspect Batch FIFO Queue]\n");
    printf("  10. Exit Application              [Free Memory & Terminate]\n");
    printDivider('-', 80);
}
