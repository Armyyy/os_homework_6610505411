# Operating System Homework

**Student:** Tanathip Jindamanee  
**University:** Kasetsart University  
**Year:** 3rd Year, Faculty of Engineering  
**Major:** Computer Engineering  
**Course:** 01204332-65 Operating System 

---

## Description

This repository contains the solutions for two homework assignments:

1. **Parallel Programming** (parallel.cpp)  
   - Demonstrates parallel computation using OpenMP.

2. **Copy-on-Write (COW) Demonstration** (cow.cpp)  
   - Demonstrates the Copy-on-Write behavior of Linux processes using `fork()`.

> Note: This software was created for educational purposes only and is **not intended for production use**.

---

## Requirements

- Linux operating system (required for `cow.cpp` due to `<sys/wait.h>`)
- g++ compiler
- OpenMP library (for parallel.cpp)

---

## Compilation Instructions

### 1. Parallel Programming Assignment
```bash
g++ -O3 -fopenmp parallel.cpp -o parallel
