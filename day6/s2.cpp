#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iterator>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <limits>

// the graph is stored as an unordered_map
// the key is the node ID
// the value is the list of connections it has. i'll store it in a struct for fun.
using node_id = size_t;
struct node
{
    std::vector<node_id> connections;
};

std::pair<size_t, std::set<node_id>> find_distance_from_point_and_equidistant_points(
    const std::unordered_map<node_id, node>& nodes,
    const node_id cal_point,
    const node_id target_point)
{
    size_t distance = 1;
    auto copied_nodes = nodes;
    bool found_distance = false;
    std::pair<size_t, std::set<node_id>> result;

    std::vector<node_id> search_pointers{cal_point};
    while (!found_distance)
    {
        std::vector<node_id> next_search_pointers{};
        auto second_copied_nodes = copied_nodes;
        for (node_id pointer : search_pointers)
        {
            // std::cout << "checking " << pointer;
            for (node_id connection : nodes.at(pointer).connections)
            {
                if (connection == target_point)
                {
                    next_search_pointers.push_back(connection);
                    result.first = distance;
                    found_distance = true;
                    break;
                }

                // std::cout << "connects " << connection;
                // if our connection is still on the board, it should be searched next
                if (second_copied_nodes.find(connection) != second_copied_nodes.end())
                {
                    second_copied_nodes.erase(connection);
                    next_search_pointers.push_back(connection);
                }
            }
            // std::cout << "erasing " << pointer << "\n";
            copied_nodes.erase(pointer);
        }

        if (next_search_pointers.empty()) break;
        if (found_distance)
        {
            result.second.insert(next_search_pointers.begin(), next_search_pointers.end());
        }

        distance++;
        search_pointers = next_search_pointers;
    }
    return result;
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

    std::unordered_map<node_id, std::pair<size_t, size_t>> calibration_points =
        {
            {1, {47, 30}},
            {2, {29, 59}},
            {3, {56, 35}}
        };
    node_id target_point = 2026;
    
    // we need to find:
    // distance from calibration point 1, 2, 3.
    // find the coordinate that perfectly triangulates to those distances from those calibration points

    std::unordered_map<node_id, size_t> distance_from_point{};
    std::set<node_id> overlapping_points{};
    for (const auto& [cal_point, cal_coords] : calibration_points)
    {
        auto found = find_distance_from_point_and_equidistant_points(nodes, cal_point, target_point);
        distance_from_point[cal_point] = found.first;
        if (overlapping_points.empty())
        {
            overlapping_points.insert(found.second.begin(), found.second.end());
        }
        else
        {
            std::set<node_id> next_set{found.second.begin(), found.second.end()};
            std::vector<node_id> intersecting;
            std::set_intersection(overlapping_points.begin(), overlapping_points.end(), next_set.begin(), next_set.end(), std::back_inserter(intersecting));
            std::set<node_id> intersecting_set{intersecting.begin(), intersecting.end()};
            overlapping_points = intersecting_set;
        }
    }


    for (const auto [cal_point, distance] : distance_from_point)
    {
        std::cout << "calibration point " << cal_point << " has distance " << distance << std::endl;
    }

    std::cout << "these points are all equidistant from the calibration points: ";
    for (const auto point : overlapping_points) std::cout << point << " ";
    std::cout << std::endl;

    size_t max_distance = 0;
    size_t min_distance = std::numeric_limits<size_t>::max();
    for (const auto point : overlapping_points)
    {
        auto found = find_distance_from_point_and_equidistant_points(nodes, point, target_point);
        max_distance = std::max(max_distance, found.first);
        min_distance = std::min(min_distance, found.first);
    }
    std::cout << "max " << max_distance << " min " << min_distance << std::endl;

    return 0;
}