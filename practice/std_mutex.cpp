#include <iostream>
#include <mutex>
#include <thread>
std::mutex mtx;
auto counter = 0;
void increment()
{
    
    for (size_t i = 0; i < 100; i++)
    {
        std::lock_guard<std::mutex>lock(mtx);
        counter++;
    }
}

int main() {
    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();

    std::cout<<"Counter : " << counter<<'\n';
}