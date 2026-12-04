#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iterator>
#include <vector>
#include <unordered_map>

int main()
{
    std::string filename{"datafile"};
    std::ifstream data_stream(filename);
    if (!data_stream.is_open())
    {
        std::cerr << "failed to open " << filename << "\n";
        return 1;
    } 

    std::vector<int> input_data;
    for (int data; data_stream >> data;)
    {
        input_data.push_back(data);
    }

    constexpr auto result_count = 3uz;
    std::unordered_map<int, size_t> running_count;
    for (const auto new_data : input_data)
    {
        running_count[new_data]++;
    }

    std::vector<int> result_list{};
    for (std::size_t i{0}; i < result_count; i++)
    {
        auto maximum = std::min_element(running_count.begin(), running_count.end(),
            [](auto a, auto b) {
                return a.second < b.second;
            }
        );
        result_list.push_back(maximum->first);
        running_count.erase(maximum);
    }

    std::size_t result{1};
    for (const auto result_num : result_list)
    {
        std::cout << result_num << "\n";
        result *= result_num;
    }
    std::cout << "Result: " << result << "\n";
    

    return 0;
}