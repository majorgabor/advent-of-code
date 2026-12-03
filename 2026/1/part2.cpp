#include <vector>
#include <fstream>
#include <optional>
#include <map>
#include <algorithm>


std::optional<std::vector<int>> readInput()
{
    std::ifstream file("2026/1/input.txt");
    if (!file.is_open())
    {
        return std::nullopt;
    }
    std::vector<int> lines;
    std::string line; 
    while (std::getline(file, line))
    {
        lines.push_back(std::stoi(line));
    }
    return lines;
}

int main()
{

    std::optional<std::vector<int>> ids = readInput();
    if (!ids.has_value() || ids->empty())
    {
        printf("No or empty input\n");
        return 0;
    }

    std::map<int, int> occurrences;
    for (int id : *ids) {
        if (occurrences.count(id))
        {
            occurrences[id] = ++occurrences[id];
        }
        else
        {
            occurrences.emplace(id, 1);
        }
    }

    std::vector<std::pair<int,int>> occurrences_vec(occurrences.begin(), occurrences.end());

    std::sort(occurrences_vec.begin(), occurrences_vec.end(),
        [](const auto& a, const auto& b)
        {
            return a.second < b.second;
        }
    );

    uint sum{1u};
    for (uint i{0u}; i < 3; i++)
    {
        // printf("%d: %d\n", occurrences_vec[i].first, occurrences_vec[i].second);
        sum *= occurrences_vec[i].first;
    }
    printf("sum: %u\n", sum);


    return 0;
}