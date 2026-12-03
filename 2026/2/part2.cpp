#include <fstream>
#include <map>
#include <set>
#include <cstdint>
#include <algorithm>


class Robot {

    std::map<char, uint> commands_;

    char current_state_{'r'};
    
    std::string steps_rev_{"roygbv"};
    const std::map<char, int> steps_{
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    uint distance_{0u};

    void travelCurrentState_()
    {
        distance_ += (commands_.at(current_state_) - 1) * 6;
    }

    void changeToFurthestState_()
    {        
        int max_state_dist{6};

        while (max_state_dist >= 0)
        {
            uint probe_dist = (steps_.at(current_state_) + max_state_dist) % 6;
                
            if (auto it = commands_.find(steps_rev_[probe_dist]); it != commands_.end())
            {
                current_state_ = steps_rev_[probe_dist];
                distance_ += max_state_dist;
                return;
            }
            else
            {
                max_state_dist--;
            }
        }
    }

public:

    Robot(std::map<char, uint> commands) : commands_(commands)
    {
        while (!commands_.empty())
        {
            changeToFurthestState_();
            
            travelCurrentState_();
            
            commands_.erase(commands_.find(current_state_));
        }
    };

    uint getTraveledDistance() const
    {
        return distance_;
    }
};


int main()
{
    std::map<char, uint> commands;

    char ch;
    std::fstream file("2026/2/input.txt");
    while (file >> ch)
    {
        commands[ch] += 1u;
    }

    Robot robot(commands);

    printf("%u\n", robot.getTraveledDistance());

    return 0;
}