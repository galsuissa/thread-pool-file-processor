#include "FileProcessor.h"
#include <fstream>
#include <iostream>

FileProcessor::FileProcessor(int numThreads) : pool(numThreads) {}

FileResult parseFile(const std::string& filePath) {
    FileResult result;
    result.filename = filePath;

    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Could not open file: " << filePath << "\n";
        return result;
    }

    std::string line;
    while (std::getline(file, line)) {
        result.totalLines++;

        // ERROR is checked first since it's the most critical level
        if (line.find("ERROR") != std::string::npos)
            result.errorCount++;
        else if (line.find("WARNING") != std::string::npos)
            result.warningCount++;
        else if (line.find("INFO") != std::string::npos)
            result.infoCount++;
    }

    return result;
}

// processes one file and stores the result — called from the thread pool
void FileProcessor::processFile(const std::string& filePath) {
    FileResult result = parseFile(filePath);

    std::lock_guard<std::mutex> lock(resultsMutex);
    results.push_back(result);
    if (--pendingTasks == 0)
        allDone.notify_one();
}

void FileProcessor::processFiles(const std::vector<std::string>& filePaths) {
    {
        std::lock_guard<std::mutex> lock(resultsMutex);
        pendingTasks = static_cast<int>(filePaths.size());
    }

    for (const std::string& path : filePaths) {
        pool.enqueueTask([this, path] {
            processFile(path);
        });
    }
}

// blocks until every file task has finished
void FileProcessor::waitForAll() {
    std::unique_lock<std::mutex> lock(resultsMutex);
    allDone.wait(lock, [this] { return pendingTasks == 0; });
}

const std::vector<FileResult>& FileProcessor::getResults() const {
    return results;
}

std::vector<FileResult> FileProcessor::processFilesSequentially(const std::vector<std::string>& filePaths) {
    std::vector<FileResult> seqResults;
    for (const std::string& path : filePaths)
        seqResults.push_back(parseFile(path));
    return seqResults;
}
