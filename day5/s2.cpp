#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iterator>
#include <vector>
#include <unordered_map>
#include <unordered_set>

namespace operations
{
size_t append(size_t display, int button)
{
    size_t result = (display * 10) + button;
    if (result > 9999) return display;
    return result;
}

size_t multiply(size_t display, int button)
{
    size_t result = display * button;
    if (result > 9999) return display;
    return result;

}

size_t divide(size_t display, int button)
{
    return display / button;
}

size_t replace(size_t display, int a, int b)
{
    std::string str_display{std::to_string(display)};
    for (auto& digit : str_display)
    {
        if (digit == '0' + a)
        {
            digit = '0' + b;
        }
    }
    return std::stoull(str_display);
}

size_t octal(size_t display)
{
    std::string output;
    for(int i = 10; i >= 0; --i) {
        output += std::to_string((((unsigned int)display) >> 3*i) & 7);
    }
    size_t result = std::stoull(output);
    if (result > 9999) return display;
    return result;
}

size_t bksp(size_t display)
{
    return display / 10;
}
}

bool try_operations_on_displays(const std::vector<std::string>& operations,
    std::unordered_set<size_t>& displays)
{
    std::unordered_set<size_t> new_displays;
    for (auto display : displays)
    {
        for (auto& operation : operations)
        {
            // it is an "append" operation
            if (operation.size() == 1)
            {
                new_displays.insert(operations::append(display, operation[0] - '0'));
            }
            else if (operation[0] == '*')
            {
                new_displays.insert(operations::multiply(display, operation[1] - '0'));
            }
            else if (operation[0] == '/')
            {
                new_displays.insert(operations::divide(display, operation[1] - '0'));
            }
            else if (operation[1] == '-')
            {
                new_displays.insert(operations::replace(display, operation[0] - '0', operation[3] - '0'));
            }
            else if (operation[0] == 'o')
            {
                new_displays.insert(operations::octal(display));
            }
            else if (operation[0] == 'b')
            {
                new_displays.insert(operations::bksp(display));
            }
        }
    }
    auto before_size = displays.size();
    displays.insert(new_displays.begin(), new_displays.end());
    if (before_size == displays.size()) return false;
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

    std::vector<std::string> operations;
    bool writing_operation = false;
    for (char data; data_stream >> data;)
    {
        if (data == '[') 
        {
            writing_operation = true;
            operations.push_back("");
            continue;
        }
        if (data == ']') writing_operation = false;

        if (writing_operation)
        {
            operations.back() += data;
        }
    }

    std::unordered_set<size_t> displays{0};
    while (try_operations_on_displays(operations, displays))
    {
        std::cout << "going one more round" << std::endl;
    }

    size_t total = 0;
    for (auto display : displays)
    {
        total += display;
        std::cout << display << "\n";
    }
    std::cout << "total : " << total << "\n";

    return 0;
}