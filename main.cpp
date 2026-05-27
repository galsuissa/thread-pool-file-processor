#include <iostream>
#include <chrono>
#include "FileProcessor.h"

static void printResults(const std::vector<FileResult>& results) {
    int totalLines   = 0;
    int totalInfo    = 0;
    int totalWarning = 0;
    int totalError   = 0;

    for (const FileResult& r : results) {
        std::cout << "File: "      << r.filename     << "\n";
        std::cout << "  Lines:   " << r.totalLines   << "\n";
        std::cout << "  INFO:    " << r.infoCount    << "\n";
        std::cout << "  WARNING: " << r.warningCount << "\n";
        std::cout << "  ERROR:   " << r.errorCount   << "\n\n";

        totalLines   += r.totalLines;
        totalInfo    += r.infoCount;
        totalWarning += r.warningCount;
        totalError   += r.errorCount;
    }

    std::cout << "=== Total ===\n";
    std::cout << "  Files:   " << results.size() << "\n";
    std::cout << "  Lines:   " << totalLines      << "\n";
    std::cout << "  INFO:    " << totalInfo        << "\n";
    std::cout << "  WARNING: " << totalWarning     << "\n";
    std::cout << "  ERROR:   " << totalError       << "\n";
}

int main() {
    std::vector<std::string> files = {
        "logs/server_01.log",
        "logs/server_02.log",
        "logs/server_03.log",
        "logs/server_04.log",
        "logs/server_05.log",
        "logs/server_06.log"
    };

    // --- Sequential ---
    auto seqStart = std::chrono::steady_clock::now();

    FileProcessor fp(3);
    std::vector<FileResult> seqResults = fp.processFilesSequentially(files);

    auto seqEnd = std::chrono::steady_clock::now();
    long long seqMs = std::chrono::duration_cast<std::chrono::milliseconds>(seqEnd - seqStart).count();

    std::cout << "=== Sequential Results ===\n\n";
    printResults(seqResults);
    std::cout << "\nSequential time: " << seqMs << " ms\n\n";

    // --- Parallel ---
    auto parStart = std::chrono::steady_clock::now();

    fp.processFiles(files);
    fp.waitForAll();

    auto parEnd = std::chrono::steady_clock::now();
    long long parMs = std::chrono::duration_cast<std::chrono::milliseconds>(parEnd - parStart).count();

    std::cout << "=== Parallel Results ===\n\n";
    printResults(fp.getResults());
    std::cout << "\nParallel time: " << parMs << " ms\n\n";

    // --- Benchmark Summary ---
    std::cout << "=== Benchmark ===\n";
    std::cout << "  Sequential: " << seqMs << " ms\n";
    std::cout << "  Parallel:   " << parMs << " ms\n";

    if (parMs > 0)
        std::cout << "  Speedup:    " << (double)seqMs / parMs << "x\n";

    return 0;
}
