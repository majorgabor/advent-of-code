#include <fstream>
#include <algorithm>
#include <optional>
#include <map>
#include <queue>
#include <set>
#include <cmath>

std::set<uint> getConnections(std::string connections)
{
    std::set<uint> conns;
    for (auto comma_pos = connections.find(','); comma_pos != std::string::npos; connections = connections.substr(comma_pos + 1), comma_pos = connections.find(','))
    {
        conns.insert(std::stoi(connections.substr(0, comma_pos)));
    }
    conns.insert(std::stoi(connections));

    return conns;
}

std::optional<std::map<uint, std::set<uint>>> readInput()
{
    std::ifstream file("2026/6/input.txt"); 
    if(!file.is_open())
    {
        return std::nullopt;
    }

    std::map<uint, std::set<uint>> instructions;

    std::string line;
    while (std::getline(file, line))
    {
        const auto dash_pos = line.find("-");
        const uint id{std::stoi(line.substr(0, dash_pos))};
        instructions.emplace(id, getConnections(line.substr(dash_pos + 1)));
    }
    

    return instructions;
}

uint findNextCornerId(const uint curr_corner_id, const std::set<uint>& forward_connection_ids, const std::map<uint, std::set<uint>>& instructions)
{
    std::set<uint> all_next_id;
    for (const uint fc_id : forward_connection_ids)
    {
        for (const uint& id : instructions.at(fc_id))
        {
            if (id == curr_corner_id)
            {
                continue;
            }
            if (!all_next_id.insert(id).second)
            {
                return id;
            }
        }
    }

    return 0u;
}

int main()
{
    auto instructions = readInput();

    if (!instructions.has_value() || instructions->empty())
    {
        printf("No or empty input!\n");
        return 1;
    }

    for (const auto& [id, connections] : *instructions)
    {
        for (const uint conn : connections)
        {
            (*instructions)[conn].insert(id);
        }
    }

    uint corner_id{0u};
    for (const auto& [id, connections] : *instructions)
    {
        if (connections.size() == 2)
        {
            corner_id = id;
            break;
        }
    }

    std::set<uint> corner_connections((*instructions)[corner_id].begin(), (*instructions)[corner_id].end());
    const uint search_area_side_size = std::floor(std::sqrt(instructions->size()) / 2);
    for (uint step{0u}; step < search_area_side_size ; step++)
    {

        const uint next_corner_id{findNextCornerId(corner_id, corner_connections, *instructions)};
        
        std::set<uint> next_corner_connections;
        for (const auto& cc : (*instructions)[next_corner_id])
        {
            if (corner_connections.find(cc) == corner_connections.end())
            {
                next_corner_connections.insert(cc);
            }
        }

        corner_id = next_corner_id;
        corner_connections = next_corner_connections;
    }

    printf("middle: %u\n", corner_id);

    return 0;
}