# day 1 solution

Data goes into a file named `datafile` in this directory.

Run the program using `make`

```sh
# star 1 solution
make s1-run

# star 2 solution
make s2-run
```

## What it does

This solution does the following:

1. Extracts every number (as an int) from the file, and put it in a vector, linear time complexity

```cpp
std::vector<int> input_data;
for (int data; data_stream >> data;)
{
    input_data.push_back(data);
}
```

2. Loop through the `input_data` list and place into a hashmap - the key is the "candidate" (the int that we retrieved from the data), and the value is the "occurences" (the number of times we have seen this candidate so far). linear time complexity

```cpp
std::unordered_map<int, size_t> running_count;
for (const auto new_data : input_data)
{
    running_count[new_data]++;
}
```

3. Iterate through the `running_count` hashmap 3 times, each time retrieving the maximum/minimum value and then erasing the maximum/minimum value. This value is then added to the result. linear time complexity

```cpp
constexpr auto result_count = 3uz;
std::vector<int> result_list{};
for (std::size_t i{0}; i < result_count; i++)
{
    // max_element as this is the solution for star #1
    auto maximum = std::max_element(running_count.begin(), running_count.end(),
        [](auto a, auto b) {
            return a.second < b.second;
        }
    );
    result_list.push_back(maximum->first);
    running_count.erase(maximum);
}
```

4. Multiply each item in `running_count` together to get the final answer. constant time complexity

```cpp
std::size_t result{1};
for (const auto result_num : result_list)
{
    result *= result_num;
}
std::cout << "Result: " << result << "\n";
```

### time complexity

the solution has O(n) / linear time complexity i think
