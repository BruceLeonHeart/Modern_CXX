#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>

/*
    简单来说，Lambda 表达式就是一个匿名函数。
    它特别适用于那些只需要使用一次、不想费心去命名的简短函数，
    例如传递给 STL 算法（如 std::sort, std::for_each）或创建线程的回调函数

    [capture_clause](parameters) mutable exception_spec -> return_type {
        // 函数体
    }

    [capture_clause] (捕获子句)：这是 Lambda 最具特色的部分。
        它定义了 Lambda 函数体可以访问哪些来自其外部作用域的变量，以及如何访问它们（按值或按引用）。
    []：不捕获任何外部变量。
    [=]：按值捕获所有外部变量。在 Lambda 内部，这些变量是只读的副本。
    [&]：按引用捕获所有外部变量。在 Lambda 内部，你可以修改这些变量。
    [var]：只按值捕获变量 var。
    [&var]：只按引用捕获变量 var。
    [this]：捕获当前类实例的 this 指针，允许你访问类的成员变量和成员函数。
    [=, &var]：按值捕获所有变量，但 var 按引用捕获。
    [&, var]：按引用捕获所有变量，但 var 按值捕获。
    [var = std::move(old_var)] (C++14+): 移动捕获，将 old_var 的所有权转移给 Lambda 内部的 var。
    (parameters) (参数列表)：和普通函数的参数列表一样。如果 Lambda 不需要参数，可以省略 ()。

    mutable (可选)：默认情况下，对于按值捕获的变量，在 Lambda 内部是 const 的，不能修改。
    如果你希望修改这些按值捕获的变量的副本，就需要使用 mutable 关键字。注意，这不会影响外部的原始变量。

    exception_spec (可选)：异常说明，例如 noexcept，表示该 Lambda 不会抛出异常。

    -> return_type (可选)：指定返回类型。在大多数情况下，
    编译器可以根据函数体中的 return 语句自动推导出返回类型，所以这个部分通常可以省略。

    { function_body } (函数体)：Lambda 的实际执行代码，和普通函数一样。
*/

// 一个辅助函数，用于打印 vector 内容
template<typename T>
void print_vector(const std::string& title, const std::vector<T>& v) {
    std::cout << title << ": ";
    for (const auto& item : v) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

class LambdaTester {
private:
    int member_variable = 100;

public:
    void run_member_test() {
        std::cout << "\n--- 8. 在类方法中使用 Lambda (捕获 this) ---" << std::endl;
        
        // [this] 捕获当前对象的 'this' 指针，允许访问成员变量和方法
        auto member_lambda = [this](int value_to_add) {
            this->member_variable += value_to_add;
            std::cout << "Lambda 内部, member_variable 变为: " << this->member_variable << std::endl;
        };

        member_lambda(10);
        std::cout << "Lambda 外部, member_variable 变为: " << this->member_variable << std::endl;
    }
};


int main() {
    std::cout << "--- C++ Lambda 表达式用法演示 ---" << std::endl;

    // 1. 基础 Lambda (配合 std::for_each)
    std::cout << "\n--- 1. 基础 Lambda (用于打印) ---" << std::endl;
    std::vector<int> nums = {2, 4, 6, 8, 10};
    print_vector("原始 vector", nums);
    std::cout << "使用 for_each 和 lambda 打印每个元素的平方: ";
    std::for_each(nums.begin(), nums.end(), [](int n) {
        std::cout << n * n << " ";
    });
    std::cout << std::endl;

    // 2. Lambda 作为比较器 (配合 std::sort)
    std::cout << "\n--- 2. Lambda 作为比较器 (用于排序) ---" << std::endl;
    std::vector<std::string> names = {"Zebra", "Apple", "Cat", "Banana"};
    print_vector("原始 names", names);
    // Lambda 定义了一个自定义排序规则 (按字符串长度)
    std::sort(names.begin(), names.end(), [](const std::string& a, const std::string& b) {
        return a.length() < b.length();
    });
    print_vector("按长度排序后", names);

    // 3. 按值捕获 [=]
    std::cout << "\n--- 3. 按值捕获 [=] ---" << std::endl;
    int factor = 10;
    std::cout << "将每个元素乘以 factor=" << factor << ": ";
    // [=] 按值捕获所有外部变量 (如 'factor')。Lambda 得到的是 'factor' 的一个副本。
    std::for_each(nums.begin(), nums.end(), [=](int n) {
        std::cout << n * factor << " ";
    });
    std::cout << std::endl;
    print_vector("按值捕获后 vector", nums);

    // 4. 按引用捕获 [&]
    std::cout << "\n--- 4. 按引用捕获 [&] ---" << std::endl;
    int sum = 0;
    // [&] 按引用捕获所有外部变量 (如 'sum')。Lambda 可以修改原始的 'sum' 变量。
    // for each的时候，使用引用访问数组，因此原数组被修改
    std::for_each(nums.begin(), nums.end(), [&](int& n) {
        n++;
        sum += n;
    });
    std::cout << "使用 lambda 计算的总和: " << sum << std::endl;
    print_vector("按引用捕获后 vector", nums);

    // 5. 特定捕获与 'mutable' 关键字
    std::cout << "\n--- 5. 特定捕获与 'mutable' ---" << std::endl;
    int counter = 0;
    // [counter] 按值捕获 'counter'。在 lambda 内部它是一个 const 副本。
    // 'mutable' 关键字允许 lambda 修改其内部的这个副本。
    auto mutable_lambda = [counter] () mutable{
        counter++;
        std::cout << "Mutable lambda 内部, counter 副本为: " << counter << std::endl;
    };
    mutable_lambda();
    /*
        Lambda 本身是一个对象，它可以拥有自己的状态。
        mutable_lambda 调用两次后，其内部的 counter 结果为 2 的根本原因在于：
        Lambda 是一个对象：auto mutable_lambda = ... 这行代码创建了一个对象（在 C++ 术语中称为“闭包对象”）。
        这个对象有自己的生命周期和内部成员。

        按值捕获创建了成员变量：捕获子句 [counter] 是按值捕获。
        这意味着在创建 mutable_lambda 对象时，它把外部 counter 变量的当前值（即 0）复制了一份，
        并将其作为自己的一个内部成员变量来存储。

        mutable 允许修改成员变量：
            默认情况下，Lambda 对象的调用运算符 operator() 是 const 的，这意味着它不能修改自己的成员变量（即捕获的变量）。
        
        关键字 mutable 的作用就是移除这个 const 限制，允许 Lambda 的函数体修改其内部成员变量。

        状态在调用之间保持：因为 mutable_lambda 是一个独立的对象，
        它内部的 counter 成员变量的状态在多次调用之间是保持不变的。
    */
    mutable_lambda(); // 2


    std::cout << "Lambda 外部, 原始 counter 仍然是: " << counter << std::endl;

    // 6. 泛型 Lambda (C++14)
    std::cout << "\n--- 6. 泛型 Lambda (C++14) ---" << std::endl;
    // 对参数使用 'auto' 关键字，使 lambda 可以处理不同类型。
    auto print_value = [](const auto& value) {
        std::cout << "泛型 lambda 打印: " << value << std::endl;
    };
    print_value(42);
    print_value("你好, 泛型世界!");
    print_value(3.14);

    // 7. 初始化捕获 (C++14)
    /*
        初始化捕获 (C++14) 这是 C++14 引入的强大功能。
        它允许你在捕获列表中声明并初始化一个新变量，这个新变量只在 Lambda 内部可见。
        这对于移动资源（如 std::unique_ptr）到 Lambda 内部至关重要，因为只移类型不能被复制捕获。
    */
    std::cout << "\n--- 7. 初始化捕获 (C++14) ---" << std::endl;
    auto ptr = std::make_unique<int>(10);
    // [p = std::move(ptr)] 将 unique_ptr 的所有权移动到 lambda 内部。
    // 原始的 'ptr' 变量会变为空。这对于只移类型至关重要。
    auto moving_lambda = [p = std::move(ptr)]() {
        if (p) {
            std::cout << "Lambda 内部, 从移动的 unique_ptr 获取的值: " << *p << std::endl;
        } else {
            std::cout << "Lambda 内部, unique_ptr 是空的。" << std::endl;
        }
    };
    moving_lambda();
    std::cout << "Lambda 外部, ptr " << (ptr ? "不是空的" : "是空的") << std::endl;

    // 8. 在类中使用 Lambda
    LambdaTester tester;
    tester.run_member_test();

    return 0;
}

