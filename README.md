# Multi-Threaded I/O Pipeline

A high-performance C program designed to parse, process, and categorize massive datasets using a concurrent Producer-Consumer architecture. Engineered for scale and speed, this pipeline successfully processed 4 billion integer values in under 30 minutes during testing on a High-Performance Computing Center (HPCC) system.

## 🚀 Overview

This project reads a massive continuous stream of integers from an input file and categorizes them into specific output files based on their mathematical properties. To avoid the bottlenecks of sequential processing, it uses POSIX threads (`pthreads`) to decouple the reading of data from the mathematical computations and file I/O operations.

### Categorizations
The program analyzes each integer and writes it to the corresponding output file(s) if it meets the criteria:
* `even.out` - Even numbers
* `odd.out` - Odd numbers
* `positive.out` - Numbers greater than 0
* `negative.out` - Numbers less than 0
* `square.out` - Perfect squares
* `cube.out` - Perfect cubes

## 🧠 Architecture

The system is built on a **Producer-Consumer model**:
* **Producer Thread:** Reads line-by-line data from the input file, converts the string characters to integers, and places them into a shared circular buffer. 
* **Consumer Thread:** Pulls integers from the shared buffer, computes their type (using `sqrt`, modulo operations, and cubic root calculations), and immediately writes the results to the respective output files.
* **Synchronization:** Thread safety and buffer state are managed strictly using a single `pthread_mutex` and two condition variables (`cv_producer`, `cv_consumer`). This prevents race conditions and ensures the producer doesn't overwrite unread data, and the consumer doesn't read empty or duplicate indices.

## 🛠️ Build and Execution

### Prerequisites
* GCC compiler
* A POSIX compliant operating system (Linux/macOS)

### Compilation
Compile the program using `gcc` and ensure you link the `pthread` and `math` libraries:

```bash
gcc -o pipeline code.c -lpthread -lm
```

### Running the Program
The executable requires exactly one argument: the path to the input file containing the integers (separated by newlines).

```bash
./pipeline <input_file.txt>
```

### Performance Metrics
The program includes a built-in CPU timer that outputs the total execution time (in seconds) upon completion, allowing for easy benchmarking across different hardware configurations.
