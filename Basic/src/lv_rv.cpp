#include <iostream>

using namespace std;

class A
{
    private:
        int* m_p;
    public:
        A()
        {
            m_p = new int[10];
            cout << "构造\n";
        }

        ~A()
        {
            delete[] m_p;
            cout << "析构\n";
        }

        // 拷贝构造函数


};


A getA()
{
    A a;
    return a;
}


int main()
{
    return 0;
}


