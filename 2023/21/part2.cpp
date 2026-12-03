#include <fstream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>

const std::vector<std::pair<int, int>> steps{{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

std::pair<int, int> operator+(std::pair<int, int> lhs, std::pair<int, int> rhs)
{
    return {lhs.first + rhs.first, lhs.second + rhs.second};
}

std::set<std::pair<int, int>> getNextSteps(const std::set<std::pair<int, int>> &starting_positions, std::vector<std::vector<bool>> &plots_in_garden, const size_t iteration, std::map<std::pair<int, int>, bool> &handled_steps)
{
    std::set<std::pair<int, int>> next_steps;

    for (auto &position : starting_positions)
    {
        // std::pair<int, int> finite_pos{
        //     ((position.first % plots_in_garden.size()) + plots_in_garden.size()) % plots_in_garden.size(),
        //     ((position.second % plots_in_garden[0].size()) + plots_in_garden[0].size()) % plots_in_garden[0].size()};

        for (auto &step : steps)
        {
            std::pair<int, int> new_pos{position + step};
            int x = ((new_pos.first % plots_in_garden.size()) + plots_in_garden.size()) % plots_in_garden.size();
            int y = ((new_pos.second % plots_in_garden[0].size()) + plots_in_garden[0].size()) % plots_in_garden[0].size();

            // if (handled_steps.count(new_pos) == 0)
            {
                if (plots_in_garden[x][y])
                {
                    next_steps.insert(new_pos);
                    handled_steps[new_pos] = (bool)(iteration % 2ul);
                }
            }
        }
        // else
        // {
        //     for (auto &step : handled_steps[finite_pos])
        //     {
        //         next_steps.insert(position + step);
        //     }
        // }
    }

    return next_steps;
}

int main()
{
    std::ifstream file("2023/21/i.txt");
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

    std::map<std::pair<int, int>, bool> handled_steps;

    std::set<std::pair<int, int>> current_positions{start_pos};
    for (size_t i{0ul}; i < 50ul; i++)
    {
        std::set<std::pair<int, int>> next_positions = getNextSteps(current_positions, plots_in_garden, i, handled_steps);
        current_positions = next_positions;
        printf("next: %ld\n", current_positions.size());
    }

    int c = std::count_if(handled_steps.begin(), handled_steps.end(), [](const auto &map_item)
                          { return map_item.second; });

    printf("c: %d\n", c);
    // printf("%ld\n", current_positions.size() + c);

    return 0;
}