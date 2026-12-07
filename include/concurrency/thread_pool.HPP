#pragma once
#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <stdexcept>
#include<atomic>
class ThreadPool
{

private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    std::mutex queue_mutex;
    std::condition_variable condition;
    bool stopping = false;
    std::atomic<int>active_tasks{0};
    void worker_loop()
    {
        while (true)
        {
            // each thread worker gets its own local variable
            std::function<void()> task;
            {
                // lock the queue
                std::unique_lock<std::mutex> lock(queue_mutex);

                // Wait for work
                condition.wait(lock, [this]
                               { return stopping || !tasks.empty(); });

                // check shutdown
                if (stopping && tasks.empty())
                {
                    return;
                }

                // Retrieve the task
                task = std::move(tasks.front());
                tasks.pop();

                
            }
            // Execute outside the lock
            try
            {
                ++active_tasks;
                task();
                --active_tasks;
            }
            catch (const std::exception &e)
            {
                std::cerr << "Task failed!!!" << e.what() << '\n';
            }
            catch (...)
            {
                std::cerr << "Task failed :unkown exception";
            }
        }
    }
    

public:
    ThreadPool(const ThreadPool &) = delete;
    ThreadPool &operator=(const ThreadPool &) = delete;

    explicit ThreadPool(size_t thread_count)
    {
        if (thread_count == 0)
        {
            throw std::invalid_argument(
                "Thread count cannot be empty");
        }
        for (size_t i = 0; i < thread_count; i++)
        {
            workers.emplace_back([this]
                                 { worker_loop(); });
        }
    }
    // This is the functoin whichproduces submit the work
    void enqueue(std::function<void()> task)
    {
        {
            std::lock_guard<std::mutex> lock(queue_mutex);
            if (stopping)
            {
                throw std::invalid_argument("Cannot enqueue task :Thread pool is stopping");
            }
            tasks.push(std::move(task));
        }
        condition.notify_one();
        
    }


    // destructor
    ~ThreadPool()
    {
        {
            std::lock_guard<std::mutex> lock(queue_mutex);
            stopping = true;
        }
        // making sure all the threads are aware of server shutdown
        condition.notify_all();


        //joining the worker thread to main thread after there work.
        for (std::thread &worker : workers)
        {
            if (worker.joinable())
            {
                worker.join();
            }
        }
    }
    int activeCount() const { return active_tasks.load(); }
};
