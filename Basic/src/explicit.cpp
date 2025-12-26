#include <iostream>

class Buffer {
public:
    // 这是一个单参数构造函数
    // explicit 
    Buffer(int size) : m_size(size) {
        std::cout << "Buffer(" << size << ") created.\n";
    }

    // 移动构造函数: 标记为 noexcept 并“掏空”源对象
    Buffer(Buffer&& other) noexcept : m_size(other.m_size) {
        std::cout << "Move constructor called.\n";
        other.m_size = 0; // 将源对象置为空状态
    }

    // 拷贝构造函数
    Buffer(const Buffer& other) : m_size(other.m_size) {
        std::cout << "Copy constructor called.\n";
    }

    // 拷贝赋值运算符
    Buffer& operator=(const Buffer& other) {
        std::cout << "Copy assignment operator called.\n";
        m_size = other.m_size;
        return *this;
    }

    Buffer& operator=(Buffer&& other) noexcept {
        std::cout << "Move assignment operator called.\n";
        m_size = other.m_size;
        return *this;
    }
        

private:
    int m_size;
};

// 这是一个接收 Buffer 对象的函数
void processBuffer(const Buffer& buf) {
    std::cout << "Processing buffer...\n";
}

int main()
{
    Buffer b(10);

    // b1首次出现，所以这里 = 不会触发 拷贝赋值运算符或者 移动赋值运算符
    // 再看右边 20 将调用隐式转换为临时对象，之后可能调用 移动构造函数
    // 而 拷贝省略将不去生成临时对象，而是直接调用带参构造函数
    Buffer b1 = 20;

    // processBuffer(30);

    // b1 = 40;



    return 0 ;
}