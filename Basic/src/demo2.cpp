// Online C++ compiler to run C++ program online
#include <iostream>
using namespace std;
void printArr(int* arr,int size)
{
    int index = 0;
    while(index < size)
    {
        cout << "arr[" << index << "] = " <<arr[index] << "\n";
        index++;
    }
    cout <<endl;
}

void Sort(int* arr)
{}

int main() {
    // Write C++ code here
    std::cout << "Try programiz.pro";
    
    int a[] = {7,3,1,5,9,4,2,6,8};
    printArr(a,9);

    return 0;
}