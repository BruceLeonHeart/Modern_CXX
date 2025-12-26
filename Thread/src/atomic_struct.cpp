#include <iostream>
#include <thread>
#include <atomic>
#include <vector>

/*
std::atomic 可以用于模板参数 T 是**“可平凡复制” (Trivially Copyable)** 的任何类型。
简单来说，一个“Plain Old Data” (POD) 结构体，即像C语言那样的、不包含虚函数、自定义构造/析构函数、虚基类等复杂特性的结构体，通常都满足这个条件。

但是，它的工作方式可能和你想象的不一样。
std::atomic<MyStruct> 并不会让结构体内部的每个成员（如 my_struct.x）的访问都变成原子的。
它保护的是对整个结构体实例的操作，主要包括：
    load(): 原子地读取整个结构体。
    store(): 原子地写入整个结构体。
    exchange(): 原子地交换整个结构体。
    compare_exchange_strong() / compare_exchange_weak(): 原子地“比较并交换”整个结构体。

修改一个受 std::atomic 保护的结构体通常需要一个“比较并交换”（Compare-And-Swap, CAS）循环，这比使用互斥锁要复杂得多，也更容易出错。

要原子地将 x 坐标加 10，你不能直接写 shared_point.x += 10;。你必须：

原子地读取（load）整个 Point 的当前值到一个本地副本。
修改本地副本的 x 值。
使用 compare_exchange_strong 尝试将修改后的本地副本写回。
如果在此期间有其他线程修改了 shared_point，compare_exchange_strong 会失败，你需要循环重试。

总而言之，对于保护结构体或类对象，你应该默认使用 std::mutex。 std::atomic<T> 是一种专家级的工具，
主要用于实现底层的无锁算法，对于常规的应用开发来说，它带来的复杂性远大于其潜在的性能优势。
*/

// Point 必须是可平凡复制的 (TriviallyCopyable)
struct Point {
    int x;
    int y;

    // 为了方便打印，我们重载一下 <<
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        return os << "Point(" << p.x << ", " << p.y << ")";
    }
};

std::atomic<Point> shared_point;

void move_point() {
    for (int i = 0; i < 1000; ++i) {
        // 这是典型的 CAS (Compare-And-Swap) 循环
        Point old_point = shared_point.load(); // 1. 原子地读取当前值
        Point new_point;
        
        do {
            // 2. 在本地副本上进行计算
            new_point = old_point;
            new_point.x += 1;
            new_point.y += 1;
            
            // 3. 尝试用新值替换旧值。
            // 如果 shared_point 的值仍然等于 old_point，操作成功，返回 true。
            // 如果在步骤1之后有其他线程修改了 shared_point，
            // 它的值将不再等于 old_point，操作失败，返回 false。
            // 失败时，old_point 会被自动更新为 shared_point 的最新值，方便下次循环。
        } while (!shared_point.compare_exchange_strong(old_point, new_point));
    }
}

int main() {
    // 初始化原子结构体
    shared_point.store({0, 0});

    std::thread t1(move_point);
    std::thread t2(move_point);

    t1.join();
    t2.join();

    // 最终结果应该是 (2000, 2000)
    std::cout << "Final point value: " << shared_point.load() << std::endl;

    return 0;
}
