#include <fstream>
#include <vector>
#include <set>

const std::vector<std::pair<int, int>> steps{{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

std::pair<int, int> operator+(std::pair<int, int> lhs, std::pair<int, int> rhs)
{
    return {lhs.first + rhs.first, lhs.second + rhs.second};
}

std::set<std::pair<int, int>> getNextSteps(const std::set<std::pair<int, int>> &starting_positions, const std::vector<std::vector<bool>> &plots_in_garden)
{
    std::set<std::pair<int, int>> next_steps;

    for (auto &position : starting_positions)
    {
        for (auto &step : steps)
        {
            std::pair<int, int> new_pos{position + step};
            if (0 <= new_pos.first && new_pos.first < plots_in_garden.size() && 0 <= new_pos.second && new_pos.second < plots_in_garden[0].size())
            {
                if (plots_in_garden[new_pos.first][new_pos.second])
                {
                    next_steps.insert(new_pos);
                }
            }
        }
    }

    return next_steps;
}

int main()
{
    std::ifstream file("2023/21/input.txt");
    if (!file.is_open())
    {
        printf("Unable to open file!");
        return 1;
    }

    std::pair<int, int> start_pos;
    std::vector<std::vector<bool>> plots_in_garden;

    size_t i{0ul};
    for (std::string line; std::getline(file, line);)
    {
        std::vector<bool> tmp_row;
        for (size_t j{0ul}; j < line.size(); j++)
        {
            if (line[j] == 'S')
            {
                start_pos = {i, j};
                tmp_row.push_back(true);
            }
            else
            {
                tmp_row.push_back(line[j] == '.');
            }
        }
        plots_in_garden.push_back(tmp_row);
        i++;
    }

    std::set<std::pair<int, int>> current_positions{start_pos};

    for (size_t i{0ul}; i < 64ul; i++)
    {
        std::set<std::pair<int, int>> next_positions = getNextSteps(current_positions, plots_in_garden);
        current_positions = next_positions;
    }
    printf("%ld\n", current_positions.size());

    return 0;
}