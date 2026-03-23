#ifndef THREADPOOL_HPP
#define THREADPOOL_HPP

/**
 * @file ThreadPool.hpp
 * @brief Basic fixed-size thread pool for asynchronous task execution.
 */

#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <memory>
#include <functional>
#include <future>

/**
 * @class ThreadPool
 * @brief Schedules callable tasks across worker threads.
 */
class ThreadPool {
private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    
    mutable std::mutex queueMutex;
    std::condition_variable conditionVar;
    
    bool stop;
    int poolSize;

    /** @brief Main loop executed by each worker thread. */
    void workerLoop();

public:
    /** @brief Construct a thread pool with @p numThreads workers. */
    explicit ThreadPool(int numThreads = 4);
    /** @brief Shutdown pool and join all worker threads. */
    ~ThreadPool();

    /**
     * @brief Enqueue a callable and return a future for its result.
     */
    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args) 
        -> std::future<typename std::result_of<F(Args...)>::type>;

    /** @brief Stop the pool and join all workers. */
    void shutdown();
    /** @brief Resize the pool target worker count. */
    void resize(int newSize);
    /** @brief Get configured worker count. */
    int getThreadCount() const;
    /** @brief Get number of queued tasks. */
    int getQueueSize() const; 
    /** @brief Block until the queue becomes empty. */
    void waitAll();

    /** @brief Print pool runtime statistics. */
    void printStats() const;
};

template<class F, class... Args>
auto ThreadPool::enqueue(F&& f, Args&&... args) 
    -> std::future<typename std::result_of<F(Args...)>::type>
{
    using return_type = typename std::result_of<F(Args...)>::type;

    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...)
    );

    std::future<return_type> res = task->get_future();

    {
        std::unique_lock<std::mutex> lock(queueMutex);
        if (stop) {
            throw std::runtime_error("enqueue on stopped ThreadPool");
        }
        tasks.emplace([task]() { (*task)(); });
    }

    conditionVar.notify_one();
    return res;
}

#endif // THREADPOOL_HPP
