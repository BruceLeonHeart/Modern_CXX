#include <iostream>
#include <thread>
using namespace std;

void version() {
    cout << "如果CMAKE工程中并未指定C++标准的版本，默认支持的版本取决于所使用的CMAKE版本以及编译器本身的默认设置。" << endl;
    cout << "通常情况下，较新版本的CMAKE会尝试使用较新版本的C++标准，但不会高于编译器所支持的最高版本。" << endl;
    cout << "例如，如果使用GCC编译器，默认情况下可能会使用C++14或C++17标准，具体取决于GCC的版本。" << endl;
    cout << "为了确保使用特定的C++标准，最好在CMakeLists.txt文件中显式指定，例如：" << endl;
    
    cout << "set(CMAKE_CXX_STANDARD 17)" << endl;

    cout << "GCC版本和C++标准版本对应关系：" << endl;
    cout << "--------------------------------" << endl;
    cout << "GCC版本\tC++标准版本" << endl;
    cout << "--------------------------------" << endl;
    cout << "GCC 4.8.x\tC++11" << endl;
    cout << "GCC 4.9.x\tC++11/C++14" << endl;
    cout << "GCC 5.x.x\tC++11/C++14" << endl;
    cout << "GCC 6.x.x\tC++11/C++14/C++17" << endl;
    cout << "GCC 7.x.x\tC++11/C++14/C++17" << endl;
    cout << "GCC 8.x.x\tC++11/C++14/C++17/C++2a" << endl;
    cout << "GCC 9.x.x\tC++11/C++14/C++17/C++2a" << endl;
    cout << "GCC 10.x.x\tC++11/C++14/C++17/C++2a" << endl;
    cout << "GCC 11.x.x\tC++11/C++14/C++17/C++20" << endl;
    cout << "GCC 12.x.x\tC++11/C++14/C++17/C++20/C++2b" << endl;
    cout << "GCC 13.x.x\tC++11/C++14/C++17/C++20/C++2b/C++2c" << endl;
    cout << "--------------------------------" << endl;
    cout << "请注意默认情况下,GCC 可能会使用较旧的标准。要使用特定版本，请使用 -std=c++XX 选项，其中 XX 是标准版本号 例如，-std=c++17" << endl;
}

int main()
{
    cout << "Hello world \n";
    version();
    return 0;
}