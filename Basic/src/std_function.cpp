#include <iostream>
#include <functional> // 引入 std::function
#include <string>

/*
std::function (在 <functional> 头文件中) 是一个通用的、多态的函数包装器。
你可以把它想象成一个“万能的函数指针”，但它比函数指针强大得多。

核心用途：以统一的方式存储、复制和调用任何“可调用”的东西，只要它们的函数签名（参数和返回值类型）匹配。
它可以包装：
    - 普通函数
    - Lambda 表达式
    - 函数对象 (Functor，即重载了 operator() 的类)
    - 类的成员函数
*/
void print_message(const std::string& msg) {
    std::cout << "Free function: " << msg << std::endl;
}

struct Functor {
    void operator()(const std::string& msg) const {
        std::cout << "Functor: " << msg << std::endl;
    }
};

int main() {
    // 声明一个 std::function，它可以包装任何“接受 const std::string&，返回 void”的 callable
    std::function<void(const std::string&)> callable_wrapper;

    // 1. 包装一个普通函数
    callable_wrapper = print_message;
    callable_wrapper("Hello from free function!");

    // 2. 包装一个 Lambda 表达式
    callable_wrapper = [](const std::string& msg) {
        std::cout << "Lambda: " << msg << std::endl;
    };
    callable_wrapper("Hello from lambda!");

    // 3. 包装一个函数对象
    //对于函数对象（Functor），std::function 做了特殊优化。
    // 你只需要将函数对象实例直接赋给 std::function 即可。
    //std::function 会自动存储该对象的副本，并在调用时调用其 operator()。
    Functor my_functor;
    callable_wrapper = my_functor;
    callable_wrapper("Hello from functor!");

    // 4. 包装类成员函数
    // 错误写法1： callable_wrapper = my_functor.operator;
    // 错误写法2： callable_wrapper = my_functor.operator();
    // callable_wrapper = [&my_functor](const std::string& msg) { my_functor(msg); };
    callable_wrapper = [&](const std::string& msg) { my_functor(msg); };
    callable_wrapper("Hello from class member function!");

    return 0;
}
