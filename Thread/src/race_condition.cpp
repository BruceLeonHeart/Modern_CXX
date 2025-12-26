#include <iostream>
#include <thread>
#include <vector>
#include <mutex> // 引入互斥锁头文件

int counter = 0;
std::mutex mtx; // 创建一个互斥锁实例

void safe_increment()
{
    for (int i = 0; i < 100000; ++i)
    {
        // 创建一个 lock_guard，它在构造时锁定了 mtx
        std::lock_guard<std::mutex> lock(mtx);
        
        // 这段代码块现在是受保护的，同一时间只有一个线程能执行
        counter++;
        
    } // 当 lock 离开作用域时，mtx 会被自动解锁
}

int main()
{
    std::thread t1(safe_increment);
    std::thread t2(safe_increment);
    
    t1.join();
    t2.join();
    
    // 输出结果总是 200000
    std::cout << "Final counter value (protected by mutex): " << counter << std::endl;
    
    return 0;
}
