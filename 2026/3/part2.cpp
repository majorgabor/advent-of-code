#include <vector>
#include <sys/types.h>
#include <fstream>
#include <cmath>
#include <optional>

struct Map
{
    std::vector<bool> layout;
    uint square_size;

    Map(const std::vector<bool>&& layout) : layout(layout), square_size(sqrt(this->layout.size())) {};
};

std::optional<Map> readInput()
{
    std::fstream file("2026/3/input.txt");
    if (!file.is_open())
    {
        return std::nullopt;
    }
    char ch;
    std::vector<bool> layout;
    while (file >> ch)
    {
        switch (ch)
        {
        case '.':
            layout.push_back(false);
            break;
        case '#':
            layout.push_back(true);
            break;
        default:
            printf("Unexpected input: %c", ch);
            break;
        }
    }

    return Map{std::move(layout)};
}


int main()
{
    std::optional<Map> map = readInput();

    if (!map.has_value() || map->layout.empty())
    {
        printf("No or empty input\n");
        return 0;
    }
    
    uint squares{0u};

    for (uint search_size{1u}; search_size <= map->square_size; search_size++)
    {
        const uint right_most_indent{map->square_size - search_size};
        for (uint left_indent{0u}; left_indent < right_most_indent; left_indent++)
        {
            const uint bottom_most_indent{map->square_size - search_size};
            for (uint top_indent{0u}; top_indent < bottom_most_indent; top_indent++)
            {
                const uint top_left{left_indent + (top_indent * map->square_size)};
                const uint top_right{top_left + search_size};
                const uint bottom_left{top_left + ((search_size) * map->square_size)};
                const uint bottom_right{bottom_left + search_size};
    
                const bool top_left_tree = map->layout[top_left];
                const bool top_right_tree = map->layout[top_right];
                const bool bottom_left_tree = map->layout[bottom_left];
                const bool bottom_right_tree = map->layout[bottom_right];
    
                if (top_left_tree && top_right_tree && bottom_left_tree && bottom_right_tree)
                {
                    squares++;
                }
                // check if there is a rotated one in
                for(uint rotation{1u}; rotation < search_size; rotation++)
                {
                    const bool top_tree = map->layout[top_left + rotation];
                    const bool right_tree = map->layout[top_right + (rotation * map->square_size)];
                    const bool bottom_tree = map->layout[bottom_right - rotation];
                    const bool left_tree = map->layout[bottom_left - (rotation * map->square_size)];
                    if (top_tree && right_tree && bottom_tree && left_tree)
                    {
                        squares++;
                    }
                }
            }
        }
    }

    printf("squares: %u\n", squares);


    return 0;
}