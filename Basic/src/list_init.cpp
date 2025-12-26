#include <iostream>
#include <vector>
#include <iterator>
#include <numeric>
#include <thread>

// template<typename ForwardIt>
// typename std::iterator_traits<ForwardIt>::value_type sum(ForwardIt first, ForwardIt last)

template<typename ForwardIt>
auto sum(ForwardIt first, ForwardIt last)
{
    // using value_type = typename std::iterator_traits<ForwardIt>::value_type;
    typedef typename std::iterator_traits<ForwardIt>::value_type value_type;
    std::size_t num_threads = std::thread::hardware_concurrency();
    std::ptrdiff_t distance = std::distance(first, last);

    if (distance > 1024000) {
        // 计算每个线程处理的元素数量
        std::size_t chunk_size = distance / num_threads;
        std::size_t remainder = distance % num_threads;

        // 存储每个线程的结果
        std::vector<value_type>results(num_threads);

        // 存储关联线程的线程对象
        std::vector<std::thread> threads;

        // 创建并启动线程
        auto start = first;
        for (std::size_t i = 0; i < num_threads; ++i) {
            auto end = std::next(start, chunk_size + (i < remainder ? 1 : 0));
            threads.emplace_back([start, end, &results, i] {
                results[i] = std::accumulate(start, end, value_type{});
                });
            start = end; // 开始迭代器不断向前
        }

        // 等待所有线程执行完毕
        for (auto& thread : threads)
            thread.join();

        // 汇总线程的计算结果
        value_type total_sum = std::accumulate(results.begin(), results.end(), value_type{});
        return total_sum;
    }

    value_type total_sum = std::accumulate(first, last, value_type{});
    return total_sum;
}

int main() {
    // std::vector<std::string>vecs{ "1","2","3","4" };
    // auto result = sum(vecs.begin(), vecs.end());
    // std::cout << result << '\n';

    std::vector<int>vecs{ 1,2,3,4};
    auto result = sum(vecs.begin(), vecs.end());
    std::cout << result << '\n';

    vecs.clear();
    for (std::size_t i = 0; i <= 1024000u; ++i) {
        // vecs.push_back(std::to_string(i));
        vecs.push_back(i);
    }
    result = sum(vecs.begin(), vecs.end());
    std::cout << result << '\n';
}