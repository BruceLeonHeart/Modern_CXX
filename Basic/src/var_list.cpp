#include <iostream>
#include <cstdarg> // C: stdarg.h
#include <cstring>


//------------------------------------------ C STYLE ----------------------------------------
// 这个函数对不定数量的整数求和。
// 第一个参数 'count' 告诉函数后面有多少个整数需要处理。
// 这个语法被称为“可变参数”（Variadic），它允许你创建能接受不定数量参数的函数。scanf printf的实现。
int sum_c_style(int count, ...) {
    int total = 0;
    
    // 1. 声明一个 va_list 来存储参数
    va_list args;

    // 2. 初始化 'args'，使其指向第一个可变参数。
    //    'count' 是 '...' 前的最后一个命名参数。
    va_start(args, count);

    // 3. 循环 'count' 次，获取每一个参数
    for (int i = 0; i < count; ++i) {
        // 4. 使用 va_arg 获取下一个参数。
        //    我们必须在这里指定正确的类型 (int)。
        //    如果提供错误的类型，是一个严重的 bug。
        total += va_arg(args, int);
    }

    // 5. 清理 va_list
    va_end(args);

    return total;
}

void test_C_style()
{
    std::cout << "C-Style Variadic Function:" << std::endl;
    
    // 正确用法
    int total = sum_c_style(4, 10, 20, 30, 40); // 10 + 20 + 30 + 40
    std::cout << "Sum(10, 20, 30, 40) = " << total << std::endl;

    // 危险用法：编译器无法保护你！
    // 我们传入了一个 double (30.5)，但函数期望的是一个 int。
    // 这会导致未定义行为 (结果很可能是垃圾值)。
    int wrong_total = sum_c_style(3, 10, 20, 30.5); 

    // long int temp = 0;
    // double f = 30.5;
    // std::cout << sizeof (long int) << sizeof (double) << std::endl;
    // memcpy(&temp, &f, sizeof(double));
    // printf("30.5 Hex: %x  %ld\n", temp,temp);
    // 这里每次输出的结果也都不一致
    std::cout << "Sum(10, 20, 30.5) = " << wrong_total << " (Undefined Behavior!)" << std::endl;
}

//------------------------------------------ C++ 14 STYLE ----------------------------------------
// C++11 可变参数模板 但是函数返回类型auto的推导特性来自C++14
// 现代 C++ 强烈推荐使用可变参数模板，因为它类型安全且更灵活。

// 递归的基准情况：当没有参数时，返回0。
auto sum_cpp_style() {
    return 0;
}

// 递归模板：将第一个参数的类型也模板化，并使用 auto 推导返回类型。
// 这样就可以处理 int, double 等混合类型的求和了。
// 注意：此处的 auto 返回类型推导是 C++14 的特性，它简化了 C++11 的写法。
template <typename T, typename... Args>
auto sum_cpp_style(T first, Args... args) {
    return first + sum_cpp_style(args...);
}

void test_cpp14_style_sum()
{
    std::cout << "\n--- C++ Variadic Templates ---" << std::endl;
    auto total_int = sum_cpp_style(10, 20, 30, 40);
    std::cout << "Recursive Sum (int): " << total_int << std::endl;

    auto total_double = sum_cpp_style(10.5, 20.0, 30.2, 40.3);
    std::cout << "Recursive Sum (double): " << total_double << std::endl;

    auto total_fold = sum_cpp_style(10, 20.5, 30, 40.2f);
    std::cout << "Fold Expression Sum (mixed): " << total_fold << std::endl;
}

//------------------------------------------ C++ 17 STYLE ----------------------------------------
// C++17 最佳实践：折叠表达式 (更简洁) / 解包不再需要递归

template <typename... Args>
auto sum_cpp_style_fold(Args... args) {
    // (args + ...) 会将参数包中的所有元素以 + 运算符连接起来
    // 例如 sum(1, 2, 3.5) 会展开为 (1 + (2 + 3.5))
    return (args + ...);
}

void test_cpp17_style_sum()
{
    std::cout << "\n--- C++ Variadic Templates ---" << std::endl;
    auto total_fold = sum_cpp_style_fold(10, 20.5, 30, 40.2f);
    std::cout << "Fold Expression Sum (mixed): " << total_fold << std::endl;
}


int main() {
    // test_C_style();
    // test_cpp14_style_sum();
    test_cpp17_style_sum();
    return 0;
}
