#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

std::mutex mtx;

void f() { 
    for(int i = 0 ; i <50;i++)
    std::cout << "❤️\n"; 
}

void f2() { 
    for(int i = 0 ; i <50;i++)
    std::cout << "😢\n"; 
}

void f3() {
    mtx.lock();
    std::cout << std::this_thread::get_id() << '\n';
    mtx.unlock();
}

void test_thread_id() {
    std::vector<std::thread> threads;
    for (std::size_t i = 0; i < 30; ++i)
        threads.emplace_back(f3);

    for (auto& thread : threads)
        thread.join();
}


void test_normal_case()
{
    std::thread t{ f };
    std::thread t2{ f2 };
    t.join();
    t2.join();
}

int main(){
    test_thread_id();
    // test_normal_case();

}