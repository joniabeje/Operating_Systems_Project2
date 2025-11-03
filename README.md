# Operating Systems – Project 2: Synchronization

**By:** Nathnael Bereketab & Jonathan Abeje  
**Course:** Operating Systems  

##  Overview

This project implements two synchronization problems in C:

### Part 1 - Process Synchronization (Dear Old Dad and Poor Student Problem)

### Part 2 – Thread Synchronization (Ben's Chili Bowl Restaurant Problem)
---

## Collaboration and Attribution

**Assistance:** ChatGPT was used as a support tool to help with code design, debugging, and breaking down each synchronization problem into smaller, more manageable steps.

All logic, code testing, and final implementation were done collaboratively by both authors.

---

## Part 1 – Process Synchronization (Semaphores)

### Files
- `psdd.c`
- `Makefile_Part1`

### Description

This program simulates the **"Dear Old Dad"** and **"Poor Student"** problem using processes and POSIX semaphores.

A shared integer (`BankAccount`) is stored in memory mapped using `mmap()`, and semaphores enforce mutual exclusion between processes to prevent race conditions.

### Compile & Run
```bash
# Compile Part 1
make -f Makefile_Part1

# Run with 1 parent (Dad) and 1 child (Student)
./psdd 1 1

# Run with both Mom and Dad + 3 students (extra credit example)
./psdd 2 3
```

### Expected Behavior

- All processes print their actions (checking, depositing, withdrawing)
- The shared `BankAccount` is updated safely with no corruption
- Mutual exclusion ensures that no two processes are in the critical section simultaneously

### Example Output
```
Dear Old Dad: Attempting to Check Balance
Dear Old Dad: Deposits $53 / Balance = $53
Poor Student: Attempting to Check Balance
Poor Student needs $25
Poor Student: Withdraws $25 / Balance = $28
Dear Old Dad: Attempting to Check Balance
Dear Old Dad: Deposits $74 / Balance = $102
Poor Student: Attempting to Check Balance
Poor Student needs $60
Poor Student: Withdraws $60 / Balance = $42
Dear Old Dad: Attempting to Check Balance
Dear Old Dad: Thinks Student has enough Cash ($42)
Poor Student: Attempting to Check Balance
Poor Student: Last Checking Balance = $42
```

---

## Part 2 – Thread Synchronization (Monitors and Condition Variables)

### Files
- `BENSCHILLIBOWL.c`
- `BENSCHILLIBOWL.h`
- `main.c`
- `Makefile_Part2`

### Description

This simulation models a restaurant (**Ben's Chili Bowl**) where:

- **Customers** place orders (producers)
- **Cooks** fulfill orders (consumers)
- A global restaurant structure (`BENSCHILLIBOWL`) manages shared data safely across multiple threads

### Compile & Run
```bash
# Compile Part 2
make -f Makefile_Part2

# Run the simulation
./main
```

### Expected Behavior

The restaurant opens with the message:
```
Restaurant is open!
```

- Customers add random orders to the shared queue
- Cooks continuously fetch and fulfill orders
- Once all orders are completed, the restaurant prints:
```
Restaurant is closed!
```

### Example Output
```
Restaurant is open!
Customer #1 added Order #1: BensHotDog
Customer #3 added Order #2: BensCake
Cook #1 fulfilled Order #1 from Customer #1 (BensHotDog)
Cook #2 fulfilled Order #2 from Customer #3 (BensCake)
Customer #4 added Order #3: BensShake
Cook #3 fulfilled Order #3 from Customer #4 (BensShake)
Restaurant is closed!
```

---
## Tools and Environment

- **Language:** C (C99)
- **Compiler:** GCC
- **Platform:** Linux (Codio / Ubuntu)
- **Libraries Used:**
  - `<pthread.h>`
  - `<semaphore.h>`
  - `<sys/mman.h>`
  - `<fcntl.h>`
  - `<unistd.h>`
  - `<time.h>`

---

*Created with ❤️ by Nathnael Bereketab & Jonathan Abeje*
