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

    // --- Parallel ---
    auto start = std::chrono::steady_clock::now();

    FileProcessor fp(3);
    fp.processFiles(files);
    fp.waitForAll();

    auto end = std::chrono::steady_clock::now();
    auto ms  = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    std::cout << "=== Parallel Results ===\n\n";
    printResults(fp.getResults());
    std::cout << "\nProcessed in " << ms << " ms\n\n";

    // --- Sequential ---
    std::cout << "=== Sequential Results ===\n\n";
    std::vector<FileResult> seqResults = fp.processFilesSequentially(files);
    printResults(seqResults);
    std::cout << "\n";

    return 0;
}
