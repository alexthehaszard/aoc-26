#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iterator>
#include <vector>
#include <unordered_map>

constexpr char tree = '#';
constexpr char ground = '.';


size_t search_for_squares(const std::vector<std::string>& board, 
    const size_t row_i, 
    const size_t col_i,
    const size_t maximum_depth)
{
    size_t count = 0;
    for (size_t depth = 1; depth < maximum_depth; depth++)
    {
        for (size_t rotation = 0; rotation < depth; rotation++)
        {
            // std::cout << "depth " << depth << " rotation " << rotation << "\n"; 
            // if (rotation == 1 && depth == 3)
                // std::cout << "here";
            try {
                char br = board.at(row_i + depth).at(col_i + depth - (2*rotation));
                char bl = board.at(row_i + depth - rotation).at(col_i - rotation);
                char tr = board.at(row_i + rotation).at(col_i + depth - rotation);
                // if (rotation == 1 && depth == 4)
                //     std::cout << br << bl << tr << "\n";
                if (br == tree
                 && bl == tree
                 && tr == tree)
                {
                    count++;
                }
            } catch (std::exception e)
            {
                // std::cout << e.what() << "\n";
                // continue;
            }
        }
    }
    return count;
}

int main()
{
    std::string filename{"datafile"};
    std::ifstream data_stream(filename);
    if (!data_stream.is_open())
    {
        std::cerr << "failed to open " << filename << "\n";
        return 1;
    }

    std::vector<std::vector<std::string>> input_data;
    input_data.push_back({});
    for (std::array<char, 2048> input_buffer; data_stream.getline(&input_buffer[0], 2048) ;)
    {
        std::string_view input_string{input_buffer.data()};
        if (input_string.size() == 0)
        {
            input_data.push_back({});
        }
        input_data.back().emplace_back(input_string);
    }

    for (auto board : input_data)
    {
        size_t count = 0;
        for (int row_i = 0; row_i < board.size(); row_i++)
        {
            for (int col_i = 0; col_i < board[row_i].size(); col_i++)
            {
                if (board[row_i][col_i] == tree)
                {
                    // std::cout << "searching " << row_i << " " << col_i << "\n";
                    count += search_for_squares(board, row_i, col_i, 142);
                }
            }
        }
        std::cout << count << "\n";
    }

    return 0;
}