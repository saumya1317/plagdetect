#include "ThreadPool.h"
#include <stdexcept>

ThreadPool::ThreadPool(size_t numThreads) : stop(false), activeTasks(0) {
    for (size_t i = 0; i < numThreads; ++i) {
        workers.emplace_back([this] {
            for (;;) {
                std::function<void()> task;
                
                {
                    std::unique_lock<std::mutex> lock(this->queueMutex);
                    this->condition.wait(lock, [this] { return this->stop || !this->tasks.empty(); });
                    
                    if (this->stop && this->tasks.empty()) {
                        return;
                    }
                    
                    task = std::move(this->tasks.front());
                    this->tasks.pop();
                }
                
                task();
                
                // Decrement active tasks counter
                {
                    std::unique_lock<std::mutex> lock(this->completionMutex);
                    --this->activeTasks;
                }
                this->completionCondition.notify_one();
            }
        });
    }
}

ThreadPool::~ThreadPool() {
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        stop = true;
    }
    
    condition.notify_all();
    
    for (std::thread& worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}

void ThreadPool::waitForCompletion() {
    std::unique_lock<std::mutex> lock(completionMutex);
    completionCondition.wait(lock, [this] { return this->activeTasks == 0; });
}

// Template specialization for submit method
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