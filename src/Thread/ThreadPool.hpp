#ifndef THREADPOOL_HPP
#define THREADPOOL_HPP

#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <memory>
#include <functional>
#include <future>

class ThreadPool {
private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    
    mutable std::mutex queueMutex;
    std::condition_variable conditionVar;
    
    bool stop;
    int poolSize;

    // Worker thread function
    void workerLoop();

public:
    // Constructor and destructor
    explicit ThreadPool(int numThreads = 4);
    ~ThreadPool();

    // Task enqueueing
    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args) 
        -> std::future<typename std::result_of<F(Args...)>::type>;

    // Thread pool management
    void shutdown();
    void resize(int newSize);
    int getThreadCount() const;
    int getQueueSize() const; 
    void waitAll();

    // Utility
    void printStats() const;
};

// Template implementation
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
