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

    std::vector<std::string> input_data;
    for (std::array<char, 2048> input_buffer; data_stream.getline(&input_buffer[0], 2048) ;)
    {
        input_data.push_back(input_buffer.data());
    }

    constexpr std::string_view board{"roygbv"};

    for (std::string_view data : input_data)
    {
        std::size_t board_pointer = 0;
        std::size_t total_count = 0;
        for (auto target : data)
        {
            do 
            {
                board_pointer = (board_pointer + 1) % board.size();
                total_count++;
            } while (target != board[board_pointer]);
        }

        std::cout << data << " " << total_count << "\n";
    }

    return 0;
}