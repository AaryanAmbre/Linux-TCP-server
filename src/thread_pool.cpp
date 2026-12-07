#include<iostream>
#include<atomic>
#include<chrono>
#include<thread>
#include<syncstream>

#include "../include/concurrency/thread_pool.HPP"

int main() {

    std::atomic<int> completed{0};

    {
        ThreadPool pool(4);

        for (int i = 1; i <= 10; i++) {

            pool.enqueue([i, &completed] {

                std::osyncstream(std::cout)
                    << "Task " << i
                    << " executing on thread "
                    << std::this_thread::get_id()
                    << '\n';

                std::this_thread::sleep_for(
                    std::chrono::seconds(1)
                );

                completed.fetch_add(1);
            });
        }

        std::cout << "All tasks submitted\n";

    } // ThreadPool destructor runs here




    
    std::cout << "Completed tasks: "
              << completed.load()
              << '\n';

    return 0;
}
