#pragma once

#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>
#include <queue>
#include <vector>
#include <stdexcept>

class ThreadPool {
public:
    /**
     * Constructor to initialize the thread pool with a specified number of threads
     * @param numThreads Number of worker threads to create
     */
    explicit ThreadPool(size_t numThreads);
    
    /**
     * Destructor to properly shut down the thread pool
     */
    ~ThreadPool();
    
    /**
     * Submit a task to the thread pool
     * @param task Function to execute
     * @return Future representing the result of the task
     */
    template<typename F, typename... Args>
    auto submit(F&& f, Args&&... args) -> std::future<typename std::result_of<F(Args...)>::type>;
    
    /**
     * Wait for all tasks to complete
     */
    void waitForCompletion();

private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    
    std::mutex queueMutex;
    std::condition_variable condition;
    bool stop;
    
    // For tracking active tasks
    std::mutex completionMutex;
    std::condition_variable completionCondition;
    size_t activeTasks;
};

// Template implementation must be in header file for proper instantiation
template<typename F, typename... Args>
auto ThreadPool::submit(F&& f, Args&&... args) -> std::future<typename std::result_of<F(Args...)>::type> {
    using returnType = typename std::result_of<F(Args...)>::type;
    
    auto task = std::make_shared<std::packaged_task<returnType()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...)
    );
    
    std::future<returnType> res = task->get_future();
    
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        
        if (stop) {
            throw std::runtime_error("submit on stopped ThreadPool");
        }
        
        tasks.emplace([task]() { (*task)(); });
    }
    
    {
        std::unique_lock<std::mutex> lock(completionMutex);
        ++activeTasks;
    }
    
    condition.notify_one();
    return res;
}