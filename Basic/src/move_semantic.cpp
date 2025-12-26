#include <iostream>
#include <string>
#include <utility> // std::move 所在的头文件
#include <vector>


/*

在 C++ 中，对象可以被复制（Copy）或移动（Move）。

复制：创建一个全新的、独立的、内容完全相同的对象。
移动：将原始对象的内部资源（比如内存、文件句柄、线程所有权等）“窃取”或“转移”给一个新的对象，
而原始对象则进入一个有效的、但未指定的状态（通常是空的），并且不应再被使用。

std::move 将一个左值（l-value，可以简单理解为有名字的、可以被取地址的变量）强制转换为一个右值引用（r-value reference）。
这个转换是在告诉编译器，这个对象可以被“移动”。

当一个函数（比如一个类的构造函数或赋值运算符）被重载以同时接受普通引用（左值引用）和右值引用时，
编译器会根据传入参数的类型选择最合适的版本。

如果传入的是一个普通变量（左值），编译器会调用拷贝版本。

如果传入的是一个临时对象或者被 std::move 转换过的对象（右值），
编译器就会调用移动版本，从而实现资源的转移而非复制。
*/
int main() {
    std::string source = "This is a very long string that requires significant memory allocation.";

    std::cout << "--- Copying ---" << std::endl;
    std::string dest1 = source; // 拷贝构造
    std::cout << "After copy, source is: \"" << source << "\"" << std::endl;
    std::cout << "After copy, dest1 is:  \"" << dest1 << "\"" << std::endl;
    std::cout << std::endl;

    std::cout << "--- Moving ---" << std::endl;
    std::string dest2 = std::move(source); // 移动构造
    std::cout << "After move, dest2 is:  \"" << dest2 << "\"" << std::endl;
    // 注意：移动后，原对象 source 的状态是未定义的（通常为空）
    std::cout << "After move, source is: \"" << source << "\"" << std::endl;

    return 0;

    /*
        拷贝操作后，source 和 dest1 各自拥有一份字符串的拷贝。
        而移动操作后，source 的内部资源（存放字符串的内存）被直接转移给了 dest2，
        source 自身变为空。移动的效率远高于拷贝，因为它避免了重新分配内存和逐字符复制。
    */
}
