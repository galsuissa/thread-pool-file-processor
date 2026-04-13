#pragma once

#include <string>
#include <vector>
#include <mutex>
#include "ThreadPool.h"

struct FileResult {
    std::string filename;
    int totalLines   = 0;
    int infoCount    = 0;
    int warningCount = 0;
    int errorCount   = 0;
};

// reads a list of .log files using a thread pool and collects per-file stats
class FileProcessor {
public:
    FileProcessor(int numThreads);

    // queue all files for processing and wait until they're all done
    void processFiles(const std::vector<std::string>& filePaths);

    const std::vector<FileResult>& getResults() const;

private:
    void processFile(const std::string& filePath);

    ThreadPool pool;

    std::vector<FileResult> results;
    std::mutex resultsMutex; // guards results while threads are writing to it
};
