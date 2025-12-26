#include <iostream>
// constexpr 可以修饰变量、函数、构造函数、lambda表达式

constexpr int f(int a)
{
    return a + 1;
}

constexpr int x = 0;
constexpr int y = f(x);

void test_constexpr_var()
{
    //修饰变量要求 编译时已知，这一点比const严格
    // const修改的表示不会改变，可能发生在运行期
}


int main()
{

}