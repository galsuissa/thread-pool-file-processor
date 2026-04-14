# Thread Pool File Processor

A C++ project focused on parallelism and multithreading. It processes multiple `.log` files concurrently using a custom-built thread pool, with each file analyzed for line counts and log level distribution (INFO, WARNING, ERROR).

## Features

- Custom thread pool built from scratch using `std::thread`, `std::mutex`, and `std::condition_variable`
- Parallel processing of multiple log files
- Per-file summary: total lines, INFO, WARNING, and ERROR counts
- Aggregated totals across all files
- Processing time measurement

## How It Works

1. `ThreadPool` manages a fixed number of worker threads. Tasks are submitted to a shared queue and picked up by whichever thread is free.
2. `FileProcessor` takes a list of file paths, submits one task per file to the pool, and waits for all tasks to complete.
3. Each task reads a file line by line and counts occurrences of `INFO`, `WARNING`, and `ERROR`.
4. Results are collected safely using a mutex, then printed once all files are done.

## Project Structure

```
.
├── ThreadPool.h         # Thread pool interface
├── ThreadPool.cpp       # Thread pool implementation
├── FileProcessor.h      # File processor interface
├── FileProcessor.cpp    # File processor implementation
├── main.cpp             # Entry point and output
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
=== Results ===

File: logs/app_01.log
  Lines:   2771
  INFO:    1842
  WARNING: 612
  ERROR:   317

File: logs/app_02.log
  Lines:   6847
  INFO:    4201
  WARNING: 1534
  ERROR:   1112

...

=== Total ===
  Files:   6
  Lines:   33995
  INFO:    21634
  WARNING: 7201
  ERROR:   5160

Processed in 14 ms
```
