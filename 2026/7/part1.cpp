#include <fstream>
#include <map>
#include <variant>
#include <optional>


struct Location
{
    int x, y;
};

Location calcLocationBetween(const Location& left, const Location& right)
{
    return {(left.x + right.x) / 2, (left.y + right.y) / 2};
}

Location calcLocationFrom(const Location& from, const Location& shift)
{
    return {from.x + shift.x, from.y + shift.y};
}

struct Between
{
    std::string left, right;
};

struct From
{
    std::string from;
    Location shift;
};

typedef std::map<std::string, std::variant<Location, Between, From>> Map;

Location parseCoordinate(const std::string& s)
{
    auto pos = s.find(",");
    return {std::stoi(s.substr(0, pos)), std::stoi(s.substr(pos + 1))};
}

Between parseBetween(const std::string& s)
{
    auto pos = s.find("a");
    return {s.substr(0, pos - 1), s.substr(pos + 4)};
}

From parseFrom(const std::string& s)
{
    auto pos = s.find(" ");
    return {s.substr(pos + 6), parseCoordinate(s.substr(0, pos))};

}

std::optional<Map> readInput()
{
    std::fstream file("2026/7/input.txt");
    if (!file.is_open())
    {
        return std::nullopt;
    }

    Map map;
    std::string line;
    while (std::getline(file, line))
    {
        const auto is_pos = line.find('i');
        const std::string location = line.substr(0, is_pos - 1);

        // at ...
        if (line[is_pos + 3] == 'a')
        {
            map[location] = parseCoordinate(line.substr(is_pos + 6));
        }
        // between ...
        else if (line[is_pos + 3] == 'b')
        {
            map[location] = parseBetween(line.substr(is_pos + 11));
        }
        // from
        else
        {
            map[location] = parseFrom(line.substr(is_pos + 3));
        }
    }

    return map;
}

Location search(const std::string& location, Map& map)
{
    if (std::holds_alternative<Location>(map[location]))
    {
        return std::get<Location>(map[location]);
    }

    if (std::holds_alternative<From>(map[location]))
    {
        auto from = std::get<From>(map[location]);
        return calcLocationFrom(search(from.from, map), from.shift);
    }

    if (std::holds_alternative<Between>(map[location]))
    {
        auto between = std::get<Between>(map[location]);
        return calcLocationBetween(
            search(between.left, map), search(between.right, map));
    }
}

int main()
{
    auto map = readInput();

    if (!map.has_value() || map->empty())
    {
        printf("No or empty input");
        return 1;
    }
    Location shovel = search("SHOVEL", *map);
    printf("SHOVEL is at %d, %d\n", shovel.x, shovel.y);

    return 0;
}