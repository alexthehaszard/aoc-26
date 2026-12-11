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

    std::vector<std::string> modified_data;
    for (std::string_view data : input_data)
    {
        std::string modified_buffer;
        std::size_t board_pointer = 0;

        std::vector<char> copied_data;
        copied_data.assign(data.begin(), data.end());

        while (!copied_data.empty())
        {
            auto found_board_item = std::find(copied_data.begin(), copied_data.end(), board[board_pointer]);
            std::cout << *found_board_item << std::endl;
            if (found_board_item != copied_data.end())
            {
                modified_buffer += *found_board_item;
                copied_data.erase(found_board_item);
            }
            else 
            {
                board_pointer = (board_pointer + board.size() - 1) % board.size();
            }
        }
        modified_data.push_back(modified_buffer);
    }

    for (std::string_view data : modified_data)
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