#pragma once

#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>
#include <queue>
#include <vector>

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