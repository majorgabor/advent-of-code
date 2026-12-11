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

uint measureDistance(const uint from, const uint to, const std::map<uint, std::set<uint>>& instructions)
{
    std::queue<std::pair<uint, uint>> q;
    std::set<uint> visited;
    visited.insert(from);
    q.push({from, 0u});
    while(!q.empty())
    {
        auto [curr, dist] = q.front();
        q.pop();
        if (curr == to)
        {
            return dist;
        }
        for (const auto& connection : instructions.at(curr))
        {
            if (visited.find(connection) == visited.end())
            {
                visited.insert(connection);
                q.push({connection, dist + 1});
            }
        }
    }
}

std::set<std::pair<uint, uint>> getCoordinatesAtDistance(const std::pair<uint,uint>& origin, const uint distance)
{
    std::set<std::pair<uint, uint>> coordinates;
    for (uint i{0u}; i <= distance; i++)
    {
        if ((int)origin.first + (int)i >= 0 && (int)origin.second + (int)(distance - i) >= 0)
            coordinates.insert({origin.first + i, origin.second + (distance - i)});
        if ((int)origin.first - (int)i >= 0 &&  (int)origin.second + (int)(distance - i) >= 0)
            coordinates.insert({origin.first - i, origin.second + (distance - i)});
        if ((int)origin.first + (int)i >= 0 && (int)origin.second - (int)(distance - i) >= 0)
            coordinates.insert({origin.first + i, origin.second - (distance - i)});
        if ((int)origin.first - (int)i >= 0 &&  (int)origin.second - (int)(distance - i) >= 0)
            coordinates.insert({origin.first - i, origin.second - (distance - i)});
    }
    return coordinates;
}

std::pair<uint, uint> getRelativeLocation(const uint id, const std::vector<uint>& corners, const std::map<uint, std::set<uint>>& instructions)
{
    std::vector<uint> dist_from_corners;
    for (const uint corner_id : corners)
    {
        const uint dist{measureDistance(corner_id, id, instructions)};
        dist_from_corners.push_back(dist);
        // printf("dist from corner: %u\n", dist);
    }

    auto circle_1 = getCoordinatesAtDistance({0, 0}, dist_from_corners[0]);
    auto circle_2 = getCoordinatesAtDistance({40, 40}, dist_from_corners[1]);
    auto circle_3 = getCoordinatesAtDistance({0, 40}, dist_from_corners[2]);
    auto circle_4 = getCoordinatesAtDistance({40, 0}, dist_from_corners[3]);

    std::set<std::pair<uint, uint>> intersection_12;
    std::set_intersection(
        circle_1.begin(), circle_1.end(),
        circle_2.begin(), circle_2.end(),
        std::inserter(intersection_12, intersection_12.end())
    );

    std::set<std::pair<uint, uint>> intersection_123;
    std::set_intersection(
        circle_3.begin(), circle_3.end(),
        intersection_12.begin(), intersection_12.end(),
        std::inserter(intersection_123, intersection_123.end())
    );

    std::set<std::pair<uint, uint>> intersection_1234;
    std::set_intersection(
        circle_4.begin(), circle_4.end(),
        intersection_123.begin(), intersection_123.end(),
        std::inserter(intersection_1234, intersection_1234.end())
    );

    return *intersection_1234.begin();
}

std::pair<uint, uint> rotate(const std::pair<uint, uint>& vector, const double rad)
{
    std::pair<int, int> result{vector};
    // shift
    result.first -= 20;
    result.second -= 20;
    // rotate
    result.first = cos(rad) * result.first - sin(rad) * result.second;
    result.second = sin(rad) * result.first + cos(rad) * result.second;
    // shift back
    result.first += 20;
    result.second += 20;

    return result;
}

std::pair<uint, uint> horizontalFlip(const std::pair<uint, uint>& vector)
{
    return {-vector.first, vector.second};

}

std::pair<int, int> getTransition(const std::pair<uint, uint>& from, const std::pair<uint, uint>& to)
{
    return {
        to.first - from.first,
        to.second - from.second
    };
}

std::pair<int, int> applyTransition(const std::pair<uint, uint>& from, const std::pair<uint, uint>& to)
{
    return {
        to.first + from.first,
        to.second + from.second
    };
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


    std::vector<uint> corners;
    for (const auto& [id, connections] : *instructions)
    {
        if (connections.size() == 2)
        {
            corners.push_back(id);
            if (corners.size() == 4lu)            
                break;
        }
    }

    std::vector<std::pair<uint, uint>> original_coordinates{
        getRelativeLocation(1, corners, *instructions),
        getRelativeLocation(2, corners, *instructions),
        getRelativeLocation(3, corners, *instructions),
        getRelativeLocation(2026, corners, *instructions)
    };
    std::vector<std::pair<uint, uint>> shifted_coordinates{
        {47, 30}, {29, 59}, {56, 35}
    };

    for (const double r : {0.0, 0.5, 1.0, 1.5})
    {
        std::pair<int, int> candidate_transition;
        for (uint i{0u}; i < 3; i++)
        {
            if (i == 0)
            {
                candidate_transition = getTransition(rotate(original_coordinates[0], r), shifted_coordinates[0]);
                continue;
            }
            else if (candidate_transition != getTransition(rotate(original_coordinates[i], r), shifted_coordinates[i]))
            {
                break;
            }

            auto result = applyTransition(rotate(original_coordinates[3], r), candidate_transition);
            printf("result: %u, %u\n", result.first, result.second);

        }
        for (uint i{0u}; i < 3; i++)
        {
            if (i == 0)
            {
                candidate_transition = getTransition(horizontalFlip(rotate(original_coordinates[0], r)), shifted_coordinates[0]);
                continue;
            }
            else if (candidate_transition != getTransition(horizontalFlip(rotate(original_coordinates[i], r)), shifted_coordinates[i]))
            {
                break;
            }
            auto result = applyTransition(horizontalFlip(rotate(original_coordinates[3], r)), candidate_transition);
            printf("result wt: %u, %u\n", result.first, result.second);
        }

    }

    
    return 0;
}