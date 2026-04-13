#include "FileProcessor.h"
#include <fstream>
#include <iostream>

FileProcessor::FileProcessor(int numThreads) : pool(numThreads) {}

// processes one file and stores the result
void FileProcessor::processFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Could not open file: " << filePath << "\n";
        return;
    }

    FileResult result;
    result.filename = filePath;

    std::string line;
    while (std::getline(file, line)) {
        result.totalLines++;

        if (line.find("ERROR") != std::string::npos)
            result.errorCount++;
        else if (line.find("WARNING") != std::string::npos)
            result.warningCount++;
        else if (line.find("INFO") != std::string::npos)
            result.infoCount++;
    }

    std::lock_guard<std::mutex> lock(resultsMutex);
    results.push_back(result);
}

void FileProcessor::processFiles(const std::vector<std::string>& filePaths) {
    for (const std::string& path : filePaths) {
        pool.enqueueTask([this, path] {
            processFile(path);
        });
    }
}

const std::vector<FileResult>& FileProcessor::getResults() const {
    return results;
}
