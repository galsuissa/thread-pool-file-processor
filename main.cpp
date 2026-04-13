#include <iostream>
#include "FileProcessor.h"

int main() {
    std::vector<std::string> files = {
        "logs/server1.log",
        "logs/server2.log",
        "logs/server3.log",
        "logs/server4.log"
    };

    FileProcessor fp(3);    // create a FileProcessor with 3 worker threads
    fp.processFiles(files); // enqueues all files, returns right away
    fp.waitForAll();        // blocks until every file is done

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

    return 0;
}
