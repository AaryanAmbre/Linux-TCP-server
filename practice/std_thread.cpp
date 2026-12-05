#include <iostream>
#include <thread>
#include <chrono>

void worker()
{
    std::this_thread::sleep_for(
        std::chrono::seconds(2)
    );

    std::cout << "Worker finished\n";
}

int main()
{
    std::thread t(worker);

    t.detach();

    std::cout << "Main finished\n";
}