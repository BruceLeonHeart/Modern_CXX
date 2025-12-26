#include <iostream>
#include <thread>

struct func {
    int& m_i;
    func(int& i) :m_i{ i } {}
    void operator()(int n)const {
        for (int i = 0; i <= n; ++i) {
            m_i += i;           // 可能悬空引用
            std::cout << "i: " << i   << " m_i: " <<  m_i  << std::endl;
        }
    }
};

void f2() { throw std::runtime_error("test f2()"); }

class thread_guard{
    std::thread& m_t;
public:
    explicit thread_guard(std::thread& t) :m_t{ t } {}
    ~thread_guard(){
        std::puts("析构");     // 打印日志 不用在乎
        if (m_t.joinable()) { // 线程对象当前关联了活跃线程
            m_t.join();
        }
    }
    thread_guard(const thread_guard&) = delete;
    thread_guard& operator=(const thread_guard&) = delete;
};
void f(){
    int n = 0;
    std::thread t{ func{n},10 };
    thread_guard g(t);
    f2(); // 可能抛出异常
}

// test pass temp var
void test_pass_temp_var()
{
    int n = 0;
    std::thread my_thread{ func{n},100 };
    my_thread.detach();        // 分离，不等待线程结束
    std::cout <<" n: " <<n << "\n";
    // 分离的线程可能还在运行
}

// test thread guard
void test_thread_guard()
{
    // f();
    try{
        f();
    }
    catch (...){}
}

int main(){
    // test_pass_temp_var();
    test_thread_guard();
}                              