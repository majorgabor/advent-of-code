#include <map>
#include <cstdint>
#include <cstdio>
#include <fstream>

class Robot {

    char current_state_{'r'};
    uint32_t distance_{0u};

    const std::map<char, int> steps_{
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

public:
    void nextStep(const char next_state)
    {
        if (steps_.at(next_state) <= steps_.at(current_state_))
        {
            distance_ += 6 - (steps_.at(current_state_) - steps_.at(next_state));
        }
        else
        {
            distance_ += (steps_.at(next_state) - steps_.at(current_state_));
        }

        current_state_ = next_state;
    };

    uint32_t getTraveledDistance() const
    {
        return distance_;
    }
};


int main()
{
    Robot robot;

    char ch;
    std::fstream file("2026/2/input.txt");
    while (file >> ch)
    {
        robot.nextStep(ch);
    }

    printf("%u\n", robot.getTraveledDistance());

    return 0;
}