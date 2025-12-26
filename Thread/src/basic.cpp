#include <iostream>
#include <thread>
#include <chrono>

// 这是一个将由新线程执行的函数
void thread_function()
{
    std::cout << "Thread function: starting work..." << std::endl;
    // 模拟一些耗时的工作
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "Thread function: finished work." << std::endl;
}

int main()
{
    std::cout << "Main thread: creating a new thread." << std::endl;
    
    // 创建一个名为 t 的新线程，它将执行 thread_function
    std::thread t(thread_function);
    
    std::cout << "Main thread: doing other work while thread t is running." << std::endl;
    
    // 等待线程 t 执行完成
    // 如果不调用 join()，当 main 函数结束时，程序可能会异常终止
    t.join();
    
    std::cout << "Main thread: thread t has finished. Exiting." << std::endl;
    
    return 0;
}
