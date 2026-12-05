#include <iostream>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <queue>

std::queue<int> tasks;
std::mutex mtx;
std::condition_variable cv;
void consumer()
{
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, []
            { return !tasks.empty(); });
    int task = tasks.front();
    tasks.pop();
    std::cout << "Processing Task : " << task << '\n';
}
void producer()
{
    {
        std::unique_lock<std::mutex> lock(mtx);
        tasks.push(100);
        std::cout << "Task Submitted \n";
    }
    cv.notify_one();
}

int main()
{
    std::thread consumer_thread(consumer);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::thread producer_thread(producer);
    consumer_thread.join();
    producer_thread.join();
    return 0;
}