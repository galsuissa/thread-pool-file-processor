#pragma once

#include <string>
#include <vector>
#include <mutex>
#include <condition_variable>
#include "ThreadPool.h"

struct FileResult {
    std::string filename;
    int totalLines   = 0;
    int infoCount    = 0;
    int warningCount = 0;
    int errorCount   = 0;
};

// reads one log file and returns its stats
FileResult parseFile(const std::string& filePath);

// reads a list of .log files using a thread pool and collects per-file stats
class FileProcessor {
public:
    FileProcessor(int numThreads);

    // enqueues all files for processing — returns immediately
    void processFiles(const std::vector<std::string>& filePaths);

    // blocks until all enqueued files are done
    void waitForAll();

    // call only after waitForAll()
    const std::vector<FileResult>& getResults() const;

    // processes files one by one without using the thread pool
    std::vector<FileResult> processFilesSequentially(const std::vector<std::string>& filePaths);

private:
    void processFile(const std::string& filePath);

    ThreadPool pool;

    std::vector<FileResult> results;
    std::mutex resultsMutex;
    std::condition_variable allDone;
    int pendingTasks = 0;
};
