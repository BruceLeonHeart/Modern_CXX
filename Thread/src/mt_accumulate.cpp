#include <thread>
#include <iostream>
#include <numeric>
#include <vector>
#include <iterator>

using namespace std;
template <typename T>
typename std::iterator_traits<T>::value_type sum(T first, T last)
{
    using value_type = typename std::iterator_traits<T>::value_type;
    auto threadNums = std::thread::hardware_concurrency();
    // cal distance
    auto distance = std::distance(first, last);
    cout << "threadNums " << threadNums << endl;
    cout << "distance " <<distance << endl;
    if (distance <= 1024)
    {
        return std::accumulate(first, last, value_type{});
    }
    else
    {
        int v1 = distance / threadNums;
        int v2 = distance % threadNums;
        vector<thread> threads;
        vector<value_type> result(threadNums);
        auto start = first;
        for (int i = 0; i < threadNums; i++)
        {
            auto end = std::next(start, v1 + ((i < v2) ? 1:0));
            threads.emplace_back([start,end,&result,i]{
                result[i] = std::accumulate(start, end, value_type{});
            });
            start = end;
        }

        for (auto& t: threads)  
        {
            t.join();
        }
        return accumulate(result.begin(), result.end(), value_type{});
    }
}



int main()
{
    vector<int> v(1025);
    iota(v.begin(), v.end(), 1);
    cout << v.size() << endl;
    for (size_t i = 0; i < 5; i++)
    {
        /* code */
        cout << v[i] << endl;
    }
    
    auto result = sum(v.begin(), v.end());
    cout << result << endl;
    return 0;
}