#ifndef HALF_ADDER_H
#define HALF_ADDER_H

#include <stdbool.h>

#define MAX_QUEUE_SIZE 100
#define MAX_STACK_SIZE 100
#define TRUTH_TABLE_ROWS 4

/* ============================================================================
 * DATA STRUCTURE DEFINITIONS
 * ============================================================================
 */

/**
 * Calculation Record Structure
 */
typedef struct {
    int id;               /* Unique calculation serial ID */
    int inputA;           /* First binary input (0 or 1) */
    int inputB;           /* Second binary input (0 or 1) */
    int sum;              /* Result of A XOR B */
    int carry;            /* Result of A AND B */
    char logicDesc[64];   /* Logic explanation */
    char source[16];      /* Source: "DIRECT" or "QUEUE" */
} CalculationRecord;

/**
 * Singly Linked List Node (Permanent Session History)
 */
typedef struct HistoryNode {
    CalculationRecord data;
    struct HistoryNode* next;
} HistoryNode;

/**
 * Stack (LIFO - Undo History Buffer)
 */
typedef struct {
    CalculationRecord items[MAX_STACK_SIZE];
    int top;
} CalculationStack;

/**
 * Circular Queue (FIFO - Pending Calculation Requests)
 */
typedef struct {
    int inputA[MAX_QUEUE_SIZE];
    int inputB[MAX_QUEUE_SIZE];
    int requestID[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int count;
} CalculationQueue;

/**
 * Half Adder Truth Table Entry (Stored in Array)
 */
typedef struct {
    int a;
    int b;
    int sum;
    int carry;
    char expression[32];
    char explanation[80];
} TruthTableEntry;

/* ============================================================================
 * FUNCTION PROTOTYPES
 * ============================================================================
 */

/* Digital Logic Core */
int computeXOR(int a, int b);
int computeAND(int a, int b);
void simulateHalfAdder(int a, int b, int* sum, int* carry, char* explanation);

/* Stack Operations */
void initStack(CalculationStack* s);
bool isStackEmpty(const CalculationStack* s);
bool isStackFull(const CalculationStack* s);
bool pushStack(CalculationStack* s, CalculationRecord record);
bool popStack(CalculationStack* s, CalculationRecord* poppedRecord);
void displayStack(const CalculationStack* s);

/* Queue Operations */
void initQueue(CalculationQueue* q);
bool isQueueEmpty(const CalculationQueue* q);
bool isQueueFull(const CalculationQueue* q);
bool enqueue(CalculationQueue* q, int a, int b, int reqId);
bool dequeue(CalculationQueue* q, int* a, int* b, int* reqId);
void displayQueue(const CalculationQueue* q);

/* Linked List Operations */
void insertHistory(CalculationRecord record);
bool deleteHistoryById(int id);
void displayHistory(void);
void searchHistory(void);
void freeHistoryList(void);

/* Feature Handlers */
void handleHalfAdderSimulator(void);
void handleDisplayTruthTable(void);
void handleAddCalculationRequest(void);
void handleProcessQueue(void);
void handleUndoLastCalculation(void);

/* Utility & Validation */
void clearInputBuffer(void);
int getBinaryInput(const char* prompt);
int getMenuChoice(void);
void printBanner(const char* title);
void printDivider(char ch, int length);
void displayMainMenu(void);

#endif /* HALF_ADDER_H */
