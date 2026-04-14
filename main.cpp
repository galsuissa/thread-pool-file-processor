#include <iostream>
#include <chrono>
#include "FileProcessor.h"

int main() {
    std::vector<std::string> files = {
        "logs/server_01.log",
        "logs/server_02.log",
        "logs/server_03.log",
        "logs/server_04.log",
        "logs/server_05.log",
        "logs/server_06.log"
    };

    auto start = std::chrono::steady_clock::now();

    FileProcessor fp(3);    // create a FileProcessor with 3 worker threads
    fp.processFiles(files); // enqueues all files, returns right away
    fp.waitForAll();        // blocks until every file is done

    auto end = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    const std::vector<FileResult>& results = fp.getResults();

    int totalLines   = 0;
    int totalInfo    = 0;
    int totalWarning = 0;
    int totalError   = 0;

    std::cout << "=== Results ===\n\n";

    for (const FileResult& r : results) {
        std::cout << "File: "      << r.filename     << "\n";
        std::cout << "  Lines:   " << r.totalLines   << "\n";
        std::cout << "  INFO:    " << r.infoCount    << "\n";
        std::cout << "  WARNING: " << r.warningCount << "\n";
        std::cout << "  ERROR:   " << r.errorCount   << "\n\n";

        // accumulate totals while iterating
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
    std::cout << "\nProcessed in " << ms << " ms\n";

    return 0;
}
