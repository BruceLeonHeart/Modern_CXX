#include <iostream>
#include <thread>
// #include <functional>
using namespace std;


void add_auto(int& a)
{
    for(int i=0;i<1000000;i++)
    {
        a++;
        cout << "a :" << a << endl;
    }
}

struct s
{
    s(int _):a(_){}
    int& a;
    void operator()()
    {
        add_auto(a);
    }
};

void local_func()
{
    int local_int = 0;
    s s_instance(local_int);
    // int& local_int_ref = local_int;
    std::thread t1(s_instance);
    t1.detach();
    // t1.join();

}

class data_wrapper
{

};



int main()
{
    local_func();
    return 0;
}