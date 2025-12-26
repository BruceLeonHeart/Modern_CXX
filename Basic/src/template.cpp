/*
    C++ 模板是 C++ 语言的基石之一，也是其强大功能和高性能的根源。
    它允许我们编写泛型代码 (Generic Code)，即不依赖于任何特定数据类型的代码。

    什么是 C++ 模板？
        模板的核心思想是**“代码生成器”**。
        你编写一个通用的代码蓝图（函数或类），并在其中使用一个或多个占位符来代表数据类型（如 T）。
        当你使用这个模板时，编译器会根据你提供的具体类型（如 int, std::string），自动为你生成一份专门处理该类型的代码。

    主要优点：
        代码重用：只需编写一次，即可用于多种数据类型。
        类型安全：所有类型检查都在编译时完成，避免了运行时的类型错误。
        高性能：模板在编译时实例化，没有运行时的额外开销（如虚函数调用），代码和手写的特定类型版本一样高效。

    如何做？
    max_value(10, 20);       // 1. 使用 int 调用
    max_value(3.14, 2.71);   // 2. 使用 double 调用
        编译器会执行一个叫做模板实例化 (Template Instantiation) 的过程。
        它会像一个代码生成器一样，为你创建两个完全独立的、类型特定的函数。
        在编译后的目标文件（.o 文件）中，确实会存在两个不同的函数符号。
    
    零开销抽象：你不需要为你不使用的东西付出任何代价。
    如果你在代码中定义了一个模板，但从未以任何方式调用（实例化）它，编译器就会完全忽略它，不会为它生成任何代码。

    模板调用的中的代码错误问题：

    C++ 对模板的编译分为两个阶段：

    阶段一：模板定义时检查 (不依赖于模板参数的检查) 当编译器第一次看到模板定义时，它会进行一次初步检查。
    它会检查那些不依赖于模板参数 T 的代码。

    语法错误：比如你少写了一个分号、括号不匹配等。
    非依赖名称的错误：比如模板内部调用了一个不存在的全局函数。 这些错误即使不调用模板，也会立刻被编译器发现并报错。

    阶段二：模板实例化时检查 (依赖于模板参数的检查) 只有当你用一个具体的类型（比如 int）去实例化模板时，
    编译器才会进行第二次、更全面的检查。这时它会检查那些依赖于模板参数 T 的代码。

    类型相关的操作：比如 a > b，编译器需要检查你实例化的类型 T 是否支持 > 运算符。
    成员访问：比如 T.some_member()，编译器需要检查类型 T 是否有这个成员函数。

    结论就是： 如果你的模板代码中有一个依赖于类型 T 的错误（例如，对 T 类型调用了一个不存在的方法），
    而你又从未实例化过这个模板，那么编译器不会报错。因为编译器没有具体的类型信息，无法判断这个操作是否合法。
*/
#include <iostream>
#include <string>
#include <vector>
#include <cstring> // For strcmp

// --- 1. 函数模板 (Function Templates) ---
// 这是一个函数模板。T 是一个模板参数，代表一个类型。
// 编译器会根据调用 max_value 时传入的参数类型，自动实例化一个特定版本的函数。
template <typename T>
T max_value(T a, T b) {
    return a > b ? a : b;
}

// --- 2. 函数模板特化 (Function Template Specialization) ---
// 对于某些特定类型，通用的模板可能无法正常工作。
// 例如，对于 C 风格字符串 (const char*)，直接比较 > 会比较指针地址，而不是字符串内容。
// 我们可以为此提供一个“特化”版本。

/*
核心区别：编译器的选择顺序
当你调用一个函数时，比如 max_value(str1, str2)，编译器会按照一套严格的规则来寻找最佳匹配：

第一步：寻找非模板函数 编译器首先会查看是否存在一个参数类型完全匹配的普通函数（非模板函数）。
如果找到了，它会立即选择这个函数，后续的步骤就不会再进行了。

第二步：寻找函数模板 如果在第一步中没有找到完美的非模板函数，编译器才会开始尝试匹配函数模板。
它会看是否能通过模板实例化（用 const char* 替换 T）来生成一个匹配的函数。

第三步：在模板中寻找特化版本 如果第二步成功了，编译器确定 max_value<T> 是一个可行的候选者，
它才会接着检查是否存在一个为该特定类型（const char*）提供的特化版本 max_value<const char*>。如果存在，就使用这个特化版本。

结论就是：一个普通的重载函数和一个模板特化版本同时存在时，重载函数会被优先选择。
*/

//这里的情况是 没有非模板函数，而模板的实现又不适用，那么只能走到第三步，使用模板特化版本。
template <>
const char* max_value<const char*>(const char* a, const char* b) {
    std::cout << "[调用 const char* 特化版本] ";
    return std::strcmp(a, b) > 0 ? a : b;
}

// --- 3. 类模板 (Class Templates) ---
// 类模板允许我们定义一个能处理任何数据类型的通用类。
template <typename T>
class Box {
private:
    T value;
public:
    Box(T val) : value(val) {}
    T get_value() const {
        return value;
    }
    void set_value(T val) {
        value = val;
    }
};

// --- 4. 别名模板 (Alias Templates, C++11) ---
// 使用 'using' 关键字可以为模板创建更易读的别名。
template <typename T>
using StringMap = std::vector<std::pair<std::string, T>>;


// --- 5. 可变参数模板 (Variadic Templates, C++11) ---
// 可变参数模板允许函数或类接受任意数量的模板参数。

// 基本情况：当没有参数时，递归结束。
void print_all() {
    std::cout << std::endl;
}

// 递归模板：处理第一个参数，然后用剩余的参数递归调用自身。
// 'Args...' 是一个模板参数包 (template parameter pack)。
// 'args...' 是一个函数参数包 (function parameter pack)。
template <typename T, typename... Args>
void print_all(T first, Args... args) {
    std::cout << first << " ";
    print_all(args...); // 递归调用，参数包 'args' 会被展开
}

// --- 6. 使用C++17 特性对 case 5进行改进

template <typename... Args>
void print_all_fold(Args... args) {
    // "折叠表达式"
    /*
    ... (省略号) 在这里，它不是参数包的声明，而是折叠运算符 (fold operator)。
    它告诉编译器：“将我左边的模式应用到参数包的每一个元素上”。

    (std::cout << args << " ") 这是模式 (pattern)。
    args 是一个占位符，在展开时，编译器会依次用参数包里的每一个实际参数来替换它。所以这个模式的含义是“打印参数，然后打印一个空格”。

    , (逗号) 这是被应用的二元运算符 (binary operator)。
    在这里，我们使用的是逗号运算符。逗号运算符会依次执行其左边和右边的表达式，并返回右边表达式的结果。
    在这个场景下，我们主要利用它的副作用——保证表达式按顺序执行，而并不关心它的返回值。

    (( ... ), ...) 整个结构组合在一起，就构成了一个一元右折叠 (unary right fold)。
    */
    ((std::cout << args << " "), ...);
    std::cout << std::endl;
}



int main() {
    std::cout << "--- C++ 模板用法演示 ---" << std::endl;

    // --- 1. 函数模板使用 ---
    std::cout << "\n--- 1. 函数模板 ---" << std::endl;
    std::cout << "max(10, 20) = " << max_value(10, 20) << std::endl; // T 被推导为 int
    std::cout << "max(3.14, 2.71) = " << max_value(3.14, 2.71) << std::endl; // T 被推导为 double

    // --- 2. 函数模板特化使用 ---
    std::cout << "\n--- 2. 函数模板特化 ---" << std::endl;
    const char* str1 = "hello";
    const char* str2 = "world";
    std::cout << "max(\"hello\", \"world\") = " << max_value(str1, str2) << std::endl; // 调用特化版本

    // --- 3. 类模板使用 ---
    std::cout << "\n--- 3. 类模板 ---" << std::endl;
    Box<int> int_box(123); // 实例化一个处理 int 的 Box
    std::cout << "int_box value: " << int_box.get_value() << std::endl;

    Box<std::string> string_box("C++ Templates"); // 实例化一个处理 string 的 Box
    std::cout << "string_box value: " << string_box.get_value() << std::endl;

    // --- 4. 别名模板使用 ---
    std::cout << "\n--- 4. 别名模板 ---" << std::endl;
    StringMap<int> user_scores; // 使用别名，比 std::vector<std::pair<std::string, int>> 清晰得多
    user_scores.push_back({"Alice", 95});
    std::cout << "使用别名模板创建的 vector, 用户: " << user_scores[0].first << ", 分数: " << user_scores[0].second << std::endl;

    // --- 5. 可变参数模板使用 ---
    std::cout << "\n--- 5. 可变参数模板 ---" << std::endl;
    std::cout << "打印不同类型的多个参数: ";
    print_all("Hello", 42, 3.14, 'X');

    // --- 6. C++17 可变参数解包使用 ---
    std::cout << "\n--- 6. C++17解包 ---" << std::endl;
    std::cout << "打印不同类型的多个参数: ";
    print_all_fold("Hello", 42, 3.14, 'X');

    return 0;
}

