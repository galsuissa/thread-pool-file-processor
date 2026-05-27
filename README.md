# Thread Pool File Processor

A C++ project focused on parallelism and multithreading. It processes multiple `.log` files using both a custom-built thread pool and a simple sequential loop, then compares their execution times.

## Features

- Custom thread pool built from scratch using `std::thread`, `std::mutex`, and `std::condition_variable`
- Parallel and sequential processing of the same log files
- Per-file summary: total lines, INFO, WARNING, and ERROR counts
- Aggregated totals across all files
- Side-by-side benchmark comparing sequential vs. parallel execution time

## How It Works

1. `ThreadPool` manages a fixed number of worker threads. Tasks are submitted to a shared queue and picked up by whichever thread is free.
2. `FileProcessor` exposes two processing modes:
   - `processFilesSequentially` — processes files one by one on the calling thread
   - `processFiles` + `waitForAll` — submits one task per file to the thread pool and blocks until all are done
3. Both modes share the same `parseFile` function, which reads a file line by line and counts `INFO`, `WARNING`, and `ERROR` occurrences.
4. `main.cpp` runs the sequential mode first, then the parallel mode, and prints a benchmark summary at the end.

## Project Structure

```
.
├── ThreadPool.h         # Thread pool interface
├── ThreadPool.cpp       # Thread pool implementation
├── FileProcessor.h      # FileProcessor interface + parseFile declaration
├── FileProcessor.cpp    # FileProcessor implementation + parseFile
├── main.cpp             # Entry point, benchmark, and output
└── logs/                # Input .log files
```

## Build and Run

Requires a C++17 compiler.

**g++:**
```bash
g++ -std=c++17 -o file_processor main.cpp ThreadPool.cpp FileProcessor.cpp
./file_processor
```

**On Windows (MSVC):**
```bash
cl /std:c++17 main.cpp ThreadPool.cpp FileProcessor.cpp /Fe:file_processor.exe
file_processor.exe
```

Make sure the `logs/` folder exists and contains `.log` files before running.

## Example Output

```
=== Sequential Results ===

File: logs/server_01.log
  Lines:   2771
  INFO:    1842
  WARNING: 612
  ERROR:   317

...

=== Total ===
  Files:   6
  Lines:   33995
  INFO:    21634
  WARNING: 7201
  ERROR:   5160

Sequential time: 28 ms

=== Parallel Results ===

File: logs/server_01.log
  Lines:   2771
  INFO:    1842
  WARNING: 612
  ERROR:   317

...

=== Total ===
  Files:   6
  Lines:   33995
  INFO:    21634
  WARNING: 7201
  ERROR:   5160

Parallel time: 11 ms

=== Benchmark ===
  Sequential: 28 ms
  Parallel:   11 ms
  Speedup:    2.54x
```
