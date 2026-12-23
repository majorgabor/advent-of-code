#include <string>

void generate(std::string& str, const uint step)
{
    std::string sequence = str.substr(step, step + 1);

    for (auto it{sequence.rbegin()}; it != sequence.rend(); it++)
    {
        str += *it;
    }
}

int main()
{
    const std::string seed{"bvprqkfh"};
    const uint password_start{1316u};
    const uint password_length{16u};

    std::string generated_str{seed};
    for (uint step{0u}; generated_str.length() < password_start + password_length; step++)
    {
        generate(generated_str, step);
    }

    const std::string password{generated_str.substr(password_start - 1, password_length)};
    printf("Password: %s\n", password.c_str());

    return 0;
}