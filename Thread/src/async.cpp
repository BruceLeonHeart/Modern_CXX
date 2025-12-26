#include <iostream>
#include <future>   // 引入 future 和 async
#include <chrono>

// 一个可能耗时较长的计算函数
// 例如从数据库返回结果
int calculate_something()
{
    std::cout << "Calculating... (this may take a moment)" << std::endl;
    std::cout << "Work thread id: " << std::this_thread::get_id() << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    return 123;
}
/*
深入解释：std::async 的启动策略
std::async 的行为由其第一个参数——启动策略（launch policy）——决定。主要有三种情况：

std::launch::async

auto fut = std::async(std::launch::async, my_function);
这会强制 std::async 在一个新的线程上立即开始执行 my_function。
这是真正的异步并发执行。你代码中的写法就是这种，可以保证任务在后台线程运行。

std::launch::deferred
auto fut = std::async(std::launch::deferred, my_function);
这表示任务被延迟执行。它不会立即启动，也不会创建新线程。
直到你对返回的 std::future 对象调用 .get() 或 .wait() 时，
my_function 才会在调用 .get() 或 .wait() 的那个线程上同步执行。这是一种“惰性求值”（lazy evaluation）。

默认策略（不指定参数）
auto fut = std::async(my_function);
当你省略启动策略时，它等同于 std::launch::async | std::launch::deferred。 
这意味着你把决定权交给了C++标准库的实现。
它会根据当前的系统负载、可用线程数等因素，自行决定是采用 async 策略（立即在新线程上运行）还是 deferred 策略（延迟执行）。

结论就是： 如果你不指定启动策略，你就无法预测你的函数是在新线程中并发执行，还是在主线程中同步执行。
这会导致程序的并发行为变得不确定。
*/

void test_async()
{
    std::cout << "Main thread: launching a calculation in the background." << std::endl;
    
    // 异步启动 calculate_something 任务
    // std::launch::async 策略确保任务在新线程上运行
    //std::async 的启动策略 需要掌握（第一个参数）
    // std::future<int> result_future = std::async(std::launch::async,calculate_something);
    std::future<int> result_future = std::async(std::launch::deferred,calculate_something);
    std::cout << "Main thread id: " << std::this_thread::get_id() << std::endl;
    std::cout << "Main thread: continuing with other work." << std::endl;
    // ... 在这里可以做其他事情 ...
    std::cout << "Main thread: now waiting for the result." << std::endl;
#if 0
    // 调用 get() 会阻塞主线程，直到后台任务完成并返回结果
    int result = result_future.get();
    
    std::cout << "The calculated result is: " << result << std::endl;
#endif
    // result_future.wait();
    // result_future.wait();
    // result_future.wait();
    int result = result_future.get();
    std::cout << "The calculated result is: " << result << std::endl;

}

void test_packaged_task()
{
#if 0 // 也可以使用function 进行wrapper
    std::function<int()> func(calculate_something);
    std::packaged_task<int()> task(func);
#endif
    std::packaged_task<int()> task(calculate_something);
    std::future<int> result_future = task.get_future();
    std::thread t(std::move(task));
    /*
    使用join还是detach?

        在这个特定的场景下，虽然 detach() 也能“正常工作”，但 join() 是唯一正确、安全且清晰的选择。
        使用 detach() 会让代码变得脆弱且难以理解。

    为什么 detach() 在这里也能“工作”？

        因为它后面紧跟着 result_future.get()。
        get() 调用本身就是一个同步点，它会阻塞主线程，直到 future 的值被准备好。
        而准备这个值的正是那个被我们 detach 的子线程。

        所以，实际上主线程还是等待了子线程，只不过这个等待行为是由 future::get() 隐式完成的，
        而不是由 thread::join() 显式完成的。

    为什么 detach() 是错误的选择？
        意图模糊，代码可读性差：detach() 的意思是“我不在乎这个线程什么时候结束，让它自生自灭吧”。
        但你紧接着就用 get() 来等待它的结果，这完全违背了 detach 的初衷。
        这会给阅读代码的人带来极大的困惑，形成了一种“假分离”的矛盾状态。
        代码脆弱，极易产生 Bug：这种模式非常危险。

        想象一下，如果未来的维护者因为某种原因注释掉或移除了 result_future.get() 这一行代码。
        现在，test_packaged_task 函数会立即返回，main 函数也可能随之结束。
        此时，被 detach 的子线程很可能还在后台运行 calculate_something。
        当主线程（即整个进程）退出时，操作系统会粗暴地终止所有仍在运行的子线程。这会导致：
            - 任务未完成。
            - 资源未被正确释放（例如，如果函数中打开了文件或网络连接）。
            - 潜在的崩溃或数据损坏。

    建议：
        对于一个 std::thread 对象，在它被销毁之前，
        你必须调用 join() 或 detach() 中的一个，否则程序会调用 std::terminate 而崩溃。

        当你需要等待线程完成并关心其结果或确保其执行完毕时，总是使用 join()。

        只有在你完全不关心线程何时结束，并且能确保线程访问的任何数据在程序退出前都有效时，
        才考虑使用 detach()（这种情况很少见，通常用于实现长时间运行的后台服务）
    */
    t.join();
    // t.detach();
    int result = result_future.get();
    std::cout << "The calculated result is: " << result << std::endl;
}

/**
 * @brief 使用 std::promise 手动在线程间传递结果
 * 
 * @param p 一个 promise 对象，工作线程将通过它发送结果
 */
void promise_worker(std::promise<int> p)
{
    try {
        // 模拟一个可能成功也可能失败的复杂任务
        std::cout << "Worker thread: performing a complex task..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));

        // 假设任务成功，履行承诺并设置值
        std::cout << "Worker thread: task successful, setting value." << std::endl;
        p.set_value(42);

        // 如果任务失败，可以这样设置异常：
        // throw std::runtime_error("Task failed!");

    } catch (...) {
        // 捕获任何异常，并通过 promise 传递出去
        p.set_exception(std::current_exception());
    }
}

void test_promise()
{
    std::promise<int> my_promise;
    std::future<int> my_future = my_promise.get_future();

    std::thread t(promise_worker, std::move(my_promise));

    std::cout << "Main thread: waiting for the result from promise..." << std::endl;
    int result = my_future.get(); // get() 会阻塞直到 promise 被履行
    std::cout << "The result from promise is: " << result << std::endl;

    t.join();
}

int main()
{
    /*
    何时使用 std::promise？对比 async 和 packaged_task
    这三者都是为了实现异步操作，但侧重点不同：

    std::async: 最高层、最简单的抽象。

        用途: 当你只想简单地“异步运行一个函数并获取其返回值”时使用。
        特点: 你不需要手动管理线程。它返回一个 future，你只需关心结果。
        
    std::packaged_task: 中层抽象，将任务与 future 绑定。

        用途: 当你需要将一个“任务”（任何可调用对象）和它的未来结果打包在一起，
            但想自己决定这个任务在何时、何地（哪个线程）执行时使用。
        特点: 它将“任务”和“结果通道”封装好，你只需要把这个包裹扔给一个线程去执行。
    std::promise: 最底层、最灵活的工具。

        用途: 当一个异步操作的结果不能通过一个简单的函数调用直接获得时使用。
            例如，结果的产生依赖于一个复杂的流程、多个回调函数、或者需要从一个基于事件的系统中手动触发。
        特点: 它将“设置结果”的动作完全从任务执行中分离出来，给了你最大的手动控制权。

    总结一下：
        如果你能用 std::async，就用它。
        如果需要自己管理线程或任务队列，但任务本身和结果的关联是直接的，就用 std::packaged_task。
        如果你需要在一个复杂的、非线性的流程中手动设置结果或异常，std::promise 就是你的终极武器。
    */
    test_async();
    // test_packaged_task();
    // test_promise();
    return 0;
}
