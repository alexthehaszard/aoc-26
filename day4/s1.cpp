#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iterator>
#include <vector>
#include <unordered_map>

bool is_repeating(std::string_view barcode, size_t instruction_count)
{
    // build our repeating string
    std::string repeating{""};
    for (size_t i = 0; i < instruction_count; i++) 
    {
        repeating += barcode[i];
    }

    // loop through the rest of the barcode, and see if it repeats
    for (size_t i = instruction_count; i < barcode.size(); i++)
    {
        char current_barcode = barcode[i];
        char current_repeating = repeating[i % instruction_count];

        // if we find one that fits into our repeating '?'
        // then set it permanently
        if (current_repeating == '?' && current_barcode != '?')
        {
            repeating[i % instruction_count] = current_barcode;
            continue;
        }

        if (current_barcode != '?'
            && current_repeating != '?'
            && current_barcode != current_repeating)
        {
            return false;
        }
    }
    std::cout << "repeating " << repeating << " \n"; 
    return true;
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

    std::vector<std::string> barcodes;
    for (std::array<char, 2048> input_buffer; data_stream.getline(&input_buffer[0], 2048) ;)
    {
        barcodes.emplace_back(input_buffer.data());
    }

    size_t total = 0;

    for (auto& barcode : barcodes)
    {
        std::cout << barcode << " ";
        // instruction count should increase
        // until we find a repeating pattern
        for (size_t instruction_count = 1; instruction_count <= barcode.size(); instruction_count++)
        {
            if (is_repeating(barcode, instruction_count)) 
            {
                total += instruction_count;
                std::cout << instruction_count << "\n";
                break;
            }
        }
    }

    std::cout << "total : " << total << "\n";

    return 0;
}