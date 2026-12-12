#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iterator>
#include <vector>
#include <unordered_map>
#include <unordered_set>

// the graph is stored as an unordered_map
// the key is the node ID
// the value is the list of connections it has. i'll store it in a struct for fun.
using node_id = size_t;
struct node
{
    std::vector<node_id> connections;
};

int main()
{
    std::string filename{"datafile"};
    std::ifstream data_stream(filename);
    if (!data_stream.is_open())
    {
        std::cerr << "failed to open " << filename << "\n";
        return 1;
    }

    std::unordered_map<node_id, node> nodes;
    for (std::array<char, 2048> input_buffer; data_stream.getline(&input_buffer[0], 2048, '-') ;)
    {
        std::string input_string{input_buffer.data()};
        node_id current_node = std::stoull(input_string);

        // if it doesn't exist, initialize it
        if (nodes.find(current_node) == nodes.end()) nodes[current_node] = {};

        for (int connection_id; data_stream >> connection_id;)
        {
            if (nodes.find(connection_id) == nodes.end()) nodes[connection_id] = {};

            // it is a bidirectional connection
            nodes[current_node].connections.push_back(connection_id);
            nodes[connection_id].connections.push_back(current_node);

            if (data_stream.peek() == ',') data_stream.get();
            else break;
        }
    }

    // find the corners
    // traverse all neighbors of each corner (4 dijkstra's searches in parallel)
    // until all corners reach each other, then we have found the center
    std::array<node_id, 4> corners;
    for (int i = 0; i < 4; i++)
    {
        auto corner = std::find_if(nodes.begin(), nodes.end(), [&](auto& node_pair)
        {
            bool is_already_a_corner = node_pair.first == corners[0]
                || node_pair.first == corners[1]
                || node_pair.first == corners[2]
                || node_pair.first == corners[3]; 
            return !is_already_a_corner && node_pair.second.connections.size() == 2;
        });
        corners[i] = corner->first;
    }

    std::cout << "corners: ";
    for (auto corner : corners) std::cout << corner << " ";
    std::cout << std::endl;

    bool found_center = false;
    std::vector<node_id> search_pointers{corners.begin(), corners.end()};
    while (!found_center)
    {
        std::vector<node_id> next_search_pointers{};
        for (node_id pointer : search_pointers)
        {
            // std::cout << "checking " << pointer;
            for (node_id connection : nodes[pointer].connections)
            {
                // std::cout << "connects " << connection;
                // if our connection is still on the board, it should be searched next
                if (nodes.find(connection) != nodes.end())
                {
                    next_search_pointers.push_back(connection);
                }
            }
            // std::cout << "erasing " << pointer << "\n";
            nodes.erase(pointer);
        }

        if (next_search_pointers.empty()) break;
        std::cout << "next ";
        for (auto next : next_search_pointers) std::cout << " " << next;
        std::cout << std::endl;

        search_pointers = next_search_pointers;
    }

    return 0;
}