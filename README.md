# Half Adder Simulator and Binary Calculation System Using Data Structures in C

An integrated academic project combining **Digital Fundamentals**, **Data Structures & Algorithms in C**, and **Software Engineering**.

---

## 📁 Project Structure

```
half_adder_system/
├── half_adder_system.c    # Complete unified single-file source code (ideal for evaluators)
├── half_adder.h           # Header file: ADT structures, logic prototypes & function definitions
├── half_adder.c           # Modular implementation: Digital gates, Stack, Queue, Linked list
├── main.c                 # Modular driver entry point
├── compile.bat            # Automated build and execution script for Windows
├── test_input.txt         # Automated test verification pipeline input script
└── README.md              # Project quickstart guide
```

---

## 🛠️ How to Compile & Run

### Method 1: Using the Automated Batch Script (Windows)
Double-click `compile.bat` or run:
```cmd
compile.bat
```

### Method 2: GCC / MinGW Command Line (Single File)
```bash
gcc -Wall -Wextra -std=c99 half_adder_system.c -o half_adder_system.exe
half_adder_system.exe
```

### Method 3: GCC Modular Compilation
```bash
gcc -Wall -Wextra -std=c99 half_adder.c main.c -o half_adder_system.exe
half_adder_system.exe
```

### Method 4: Linux / macOS
```bash
gcc -Wall -Wextra -std=c99 half_adder_system.c -o half_adder_system
./half_adder_system
```

---

## 🌟 System Features & Menu Options

1. **Half Adder Simulator:** Accepts binary inputs (0 or 1), computes Sum ($A \oplus B$) and Carry ($A \cdot B$), displays truth logic, pushes to Stack, and saves to Linked List.
2. **Display Truth Table:** Renders the static array-backed 4-state Half Adder truth table.
3. **Add Calculation Request:** Enqueues binary calculation requests into a FIFO Queue for batch processing.
4. **Process Queue:** Dequeues batch requests in FIFO sequence, executes circuit evaluations, and synchronizes with Stack and History.
5. **View Calculation History:** Traverses dynamic Singly Linked List showing all session computations.
6. **Undo Last Calculation:** Pops the top operation from LIFO Stack and excises the matching record from the Linked List.
7. **Search Calculation History:** Multi-attribute search across session records (by Record ID, Input tuple, or Output tuple).
8. **Display Stack Status:** Inspects the current state of the Undo Stack.
9. **Display Queue Status:** Inspects pending requests in the batch Queue.
10. **Exit Application:** Frees all dynamically allocated memory and terminates safely.

---

## 📖 Comprehensive Software Engineering Documentation
For the complete 24-section software engineering dissertation (including DFDs, Flowcharts, SDLC analysis, and Viva Voce preparation), refer to:
- `academic_project_documentation.md` in the system artifacts directory.
