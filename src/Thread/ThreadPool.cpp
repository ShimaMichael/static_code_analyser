#include "ThreadPool.hpp"
#include <iostream>

ThreadPool::ThreadPool(int numThreads)
    : stop(false), poolSize(numThreads) {
    
    if (numThreads <= 0) {
        poolSize = std::thread::hardware_concurrency();
    }

    // Create worker threads
    for (int i = 0; i < poolSize; ++i) {
        workers.emplace_back([this] { this->workerLoop(); });
    }
}

ThreadPool::~ThreadPool() {
    shutdown();
}

void ThreadPool::workerLoop() {
    while (true) {
        std::function<void()> task;

        {
            std::unique_lock<std::mutex> lock(queueMutex);
            
            // Wait until there's a task or stop signal
            conditionVar.wait(lock, [this] {
                return !tasks.empty() || stop;
            });

            // Exit if stopped and no tasks
            if (stop && tasks.empty()) {
                return;
            }

            // Get task from queue
            if (!tasks.empty()) {
                task = std::move(tasks.front());
                tasks.pop();
            }
        }

        // Execute task outside of lock
        if (task) {
            task();
        }
    }
}

void ThreadPool::shutdown() {
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        stop = true;
    }

    // Notify all workers to wake up and exit
    conditionVar.notify_all();

    // Wait for all threads to finish
    for (std::thread& worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }

    workers.clear();
}

void ThreadPool::resize(int newSize) {
    if (newSize <= 0) return;
    if (newSize == poolSize) return;

    if (newSize < poolSize) {
        poolSize = newSize;
        return;
    }

    int threadsToAdd = newSize - poolSize;
    for (int i = 0; i < threadsToAdd; ++i) {
        workers.emplace_back([this] { this->workerLoop(); });
    }
    poolSize = newSize;
}

int ThreadPool::getThreadCount() const {
    return poolSize;
}

int ThreadPool::getQueueSize() const {
    std::unique_lock<std::mutex> lock(queueMutex);
    return tasks.size();
}

void ThreadPool::waitAll() {
    while (true) {
        {
            std::unique_lock<std::mutex> lock(queueMutex);
            if (tasks.empty()) {
                return;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void ThreadPool::printStats() const {
    std::unique_lock<std::mutex> lock(queueMutex);
    std::cout << "=== ThreadPool Statistics ===" << std::endl;
    std::cout << "Active threads: " << poolSize << std::endl;
    std::cout << "Pending tasks: " << tasks.size() << std::endl;
    std::cout << "Thread pool " << (stop ? "STOPPED" : "RUNNING") << std::endl;
}
