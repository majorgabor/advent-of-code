#include <optional>
#include <vector>
#include <string>
#include <fstream>
#include <set>


std::optional<std::vector<std::string>> readInput()
{
    std::fstream file("2026/4/input.txt");
    if (!file.is_open())
    {
        return std::nullopt;
    }

    std::vector<std::string> buffer;
    std::string line;
    while (std::getline(file, line))
    {
        buffer.push_back(line);
    }
    return buffer;
}

bool compareSequence(std::string& a, const std::string& b)
{
    for (uint i{0u}; i < b.length(); i++)
    {
        if (a[i] == '?')
        {
            a[i] = b[i];
            continue;
        }
        if (b[i] == '?')
        {
            continue;
        }
        if (a[i] != b[i])
        {
            return false;
        }
    }

    return true;
}

uint shortestSequence(const std::string& input)
{
    std::set<char> colors{input.begin(), input.end()};
    colors.erase('?');

    if (colors.empty())
    {
        return 1u;
    }

    std::string sequence = input.substr(0, colors.size());

    uint i{sequence.length()};
    while (i <= input.length())
    {
        if (compareSequence(sequence, input.substr(i, sequence.length())))
        {
            i += sequence.length();
        }
        else
        {
            sequence = input.substr(0, sequence.length() + 1);
            i = sequence.length();
        }
    }

    return sequence.length();
}

int main()
{
    std::optional<std::vector<std::string>> barcodes = readInput();
    if (!barcodes.has_value() || barcodes->empty())
    {
        printf("No or empty input");
        return 1;
    }

    uint n_instructions{0u};
    for (const std::string& barcode : *barcodes)
    {
        n_instructions += shortestSequence(barcode);
    }

    printf("%u\n", n_instructions);
 

    return 0;
}