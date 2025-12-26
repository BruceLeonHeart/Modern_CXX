#include <iostream>
#include <thread>


void f(int, int& a) { // a 并非引用了局部对象 n
    std::cout << &a << '\n'; 
}


// test pass value
void test_pass_value()
{
    int n = 1;
    std::cout << &n << '\n';
    std::thread t{ f, 3, std::ref(n) };
    t.join();
}


struct move_only {
    move_only() { std::puts("默认构造"); }
    move_only(const move_only&) = delete;

    // move_only(const move_only&)
    // {
    //     std::puts("拷贝构造");
    // };
    move_only(move_only&&)noexcept {
        std::puts("移动构造");
    }
};

void f2(move_only){}

void test_pass_obj(){
    move_only obj;
    // std::thread t{ f2,obj };
    std::thread t{ f2,std::move(obj) };
    t.join();
}

int main() {
    // test_pass_value();
    test_pass_obj();
}