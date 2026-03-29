#include "ThreadPool.h"
#include <iostream>

// mutex to avoid garbled output when multiple threads print at the same time
static std::mutex printMutex;

// prints a message without output getting mixed up between threads
static void safePrint(const std::string& message) {
    std::lock_guard<std::mutex> lock(printMutex);
    std::cout << message << "\n";
}

// creates the pool and spawns numThreads worker threads
ThreadPool::ThreadPool(int numThreads) {
    for (int i = 0; i < numThreads; ++i) {
        workers.emplace_back(&ThreadPool::workerLoop, this);
    }
}

// adds a task to the queue and wakes a worker
void ThreadPool::enqueueTask(std::function<void()> task) {
    {   
        // protect shared queue with a lock while adding a task.
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.push(task);
    }
    condition.notify_one();
}

// each worker runs this loop, waiting for and executing tasks until shutdown
void ThreadPool::workerLoop() {
    std::string tid = std::to_string(
        std::hash<std::thread::id>{}(std::this_thread::get_id()) % 10000
    );
    safePrint("  [worker " + tid + "] ready");

    while (true) {
        std::function<void()> task;

        {
            std::unique_lock<std::mutex> lock(queueMutex);

            // wait for tasks or shutdown.
            condition.wait(lock, [this] {
                return !taskQueue.empty() || stopping;
            });

            if (stopping && taskQueue.empty()) {
                safePrint("  [worker " + tid + "] shutting down");
                return;
            }

            // grab the task and release the lock before running it
            task = std::move(taskQueue.front());
            taskQueue.pop();
        }

        safePrint("  [worker " + tid + "] picked up a task");
        task();
        safePrint("  [worker " + tid + "] finished task");
    }
}

// signals all workers to stop and waits for them to finish
ThreadPool::~ThreadPool() {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        stopping = true;
    }

    condition.notify_all();

    for (std::thread& worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}
