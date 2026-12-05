#include <iostream>
#include <functional>
#include <queue>

int main()
{
    std::queue<std::function<void()>> tasks;
    tasks.push([]
               { std::cout << "Task A\n"; });
    tasks.push([]
               { std::cout << "Task B\n"; });
    tasks.push([]
               { std::cout << "Task C\n"; });

    while (!tasks.empty())
    {
        tasks.front()();
        tasks.pop();    
    }

    
    return 0;
}