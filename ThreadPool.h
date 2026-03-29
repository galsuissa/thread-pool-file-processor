#pragma once

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>

// manages a pool of worker threads that pick up tasks from a shared queue
class ThreadPool {
public:
    explicit ThreadPool(int numThreads);

    void enqueueTask(std::function<void()> task);

    ~ThreadPool();

    // can't copy a thread pool
    ThreadPool(const ThreadPool&)            = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

private:
    void workerLoop();

    std::vector<std::thread> workers;
    std::queue<std::function<void()>> taskQueue;

    std::mutex queueMutex;
    std::condition_variable condition;

    bool stopping = false; // tells workers to exit when true
};
