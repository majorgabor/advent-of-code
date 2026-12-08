#include <sys/types.h>
#include <cmath>
#include <string>
#include <algorithm>
#include <set>
#include <stdexcept>
#include <numeric>


class FancyMicrowave
{
    uint display{0u};

    void add(const uint number)
    {
        display = (display * 10) + number;
    }

    void divide(const uint number)
    {
        display /= number;
    }

    void multiply(const uint number)
    {
        display *= number;
    }

    void replace(const char from, const char to)
    {
        std::string s{std::to_string(display)};
        std::replace(s.begin(), s.end(), from, to);
        display = std::stoi(s);
    }

    void oct()
    {
        if (display == 0)
            return;
        uint dec{display};
        std::string octa_s{""};
        while (dec > 0)
        {
            octa_s = std::to_string(dec % 8) + octa_s;
            dec /= 8;
        }
        display = std::stoi(octa_s);
        
        
    }

    void bksp()
    {
        display = std::floor(display / 10);
    }

public:
    void execute(const std::string& button)
    {
        if (button == "[oct]")
            oct();
        else if (button == "[7]")
            add(7);
        else if (button == "[0->5]")
            replace('0', '5');
        else if (button == "[*7]")
            multiply(7);
        else if (button == "[/3]")
            divide(3);
        else if (button == "[1->9]")
            replace('1', '9');
        else if (button == "[*6]")
            multiply(6);
        else if (button == "[bksp]")
            bksp();
        else if (button == "[1]")
            add(1);
    }

    uint getDisplay() const
    {
        return display;
    }
};

void iterate(const uint level, FancyMicrowave fm, const std::string& button, std::set<uint>& possible_numbers)
{   
    fm.execute(button);


    if(fm.getDisplay() > 9999 || possible_numbers.count(fm.getDisplay()))
    {
        return;
    }
    possible_numbers.insert(fm.getDisplay());

        
    iterate(level + 1, fm, "[oct]", possible_numbers);
    
    iterate(level + 1, fm, "[7]", possible_numbers);

    iterate(level + 1, fm, "[0->5]", possible_numbers);
    
    iterate(level + 1, fm, "[*7]", possible_numbers);

    iterate(level + 1, fm, "[/3]", possible_numbers);

    iterate(level + 1, fm, "[1->9]", possible_numbers);

    iterate(level + 1, fm, "[*6]", possible_numbers);

    iterate(level + 1, fm, "[bksp]", possible_numbers);

    iterate(level + 1, fm, "[1]", possible_numbers);
};

int main()
{
    FancyMicrowave fm;

    std::set<uint> possible_outcomes;

    iterate(0, fm, "[7]", possible_outcomes);
    iterate(0, fm, "[0->5]", possible_outcomes);
    iterate(0, fm, "[1]", possible_outcomes);
    

    printf("possible outcomes: %lu\n", possible_outcomes.size());

    printf("%u\n",std::accumulate(possible_outcomes.begin(), possible_outcomes.end(), 0u));


    return 0;
}