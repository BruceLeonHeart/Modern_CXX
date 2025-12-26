#include <iostream>
#include <thread>
#include <iomanip>

void test_sleep_for()
{
    std::cout << std::this_thread::get_id() << '\n';
    // C++ 11
    // std::this_thread::sleep_for(std::chrono::seconds(3));

    // C++ 14
    using namespace std::chrono_literals;
    std::this_thread::sleep_for(3s);
    std::thread t{ [] {
        std::cout << std::this_thread::get_id() << '\n';
    } };
    t.join();
}


void test_sleep_until()
{
    auto now = std::chrono::system_clock::now();
    auto now_time  = std::chrono::system_clock::to_time_t(now);
    // 方式1: 调用 iomanip 来操纵io
    // std::cout << std::put_time(std::localtime(&now_time), "%Y-%m-%d %H:%M:%S") << '\n';

    // 或者 方式2:
    std::cout << std::ctime(&now_time) << '\n';

    using namespace std::chrono_literals;
    auto wake = now + 3s;
    auto wake_time  = std::chrono::system_clock::to_time_t(wake);
    std::this_thread::sleep_until(wake);

    
    std::cout << std::ctime(&wake_time) << '\n';

}


int main() {
    test_sleep_until();
}