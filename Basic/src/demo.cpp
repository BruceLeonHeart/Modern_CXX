#include <iostream>
#include <iterator>
#include <vector>
#include <atomic>
#include <thread>
 
// std::atomic<int> count{1000};
int count{100000};

void decrease()
{
    for (int i = 0; i < 10000;i++)
    {
        count--;
    }
    // count--;
}


int main()
{

    std::vector<std::thread> threads;
    for (int i = 0; i < 10;i++)
    {
        threads.emplace_back(decrease);
    }

    // std::cout << count.load() << std::endl;
    for (auto& t : threads)
    {
        t.join();
    }

    // std::cout << count.load() << std::endl;
    std::cout << count << std::endl;
    return 0;

    // std::vector<int> v{4, 5, 6};
 
    // auto it = v.begin();
    // auto nx = std::next(it, 2);
    // std::cout << *it << ' ' << *nx << '\n';
 
    // it = v.end();
    // std::cout << *it << ' ' << *nx << '\n';
    // nx = std::next(it, -2);
    // std::cout << ' ' << *nx << '\n';
}