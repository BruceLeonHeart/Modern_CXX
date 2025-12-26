#include <iostream>
#include <thread>
#include <vector>
#include <atomic> // 引入原子操作头文件


/*
对于像计数器递增这样的简单操作，使用互斥锁的开销可能有点大。
C++标准库在 <atomic> 头文件中提供了一套原子类型 std::atomic。
对原子类型的操作是不可分割的，从而天然地避免了竞态条件，并且通常比互斥锁更高效。
*/

// 使用原子整型作为计数器
std::atomic<int> atomic_counter(0);

void atomic_increment()
{
    for (int i = 0; i < 100000; ++i)
    {
        // 这个 ++ 操作是原子性的，不会被中断
        atomic_counter++;
    }
}

int main()
{
    std::thread t1(atomic_increment);
    std::thread t2(atomic_increment);
    
    t1.join();
    t2.join();
    
    // 输出结果总是 200000
    std::cout << "Final counter value (using atomic): " << atomic_counter << std::endl;
    
    return 0;
}
