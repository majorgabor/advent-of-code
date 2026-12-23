#include <string>
#include <cmath>


std::pair<double, double> quadratic(const double a, const double b, const double c)
{
    const double x = std::sqrt((b * b) - 4 * a * c);
    return {(-b + x) / 2.0 * a , (-b - x) / 2.0 * a};
}

double getStep(const long position, const uint base_length)
{
    const auto roots{quadratic(1.0, -1.0, -2.0 * (position - base_length))};
    return roots.first;
}

long oneToN(const long n)
{
    return (n * (n - 1u)) / 2u;
}


int main()
{
    const std::string seed{"bvprqkfh"};
    const long password_start{100000000001316u};
    const uint password_length{16u};

    for (uint pos{0u}; pos < password_length; pos++)
    {
        long position{password_start + pos};
        while (position > seed.length())
        {
            const double step{getStep(position, seed.length())};
            position = std::ceil(step - 1) + oneToN(std::ceil(step)) + seed.length() - position;
        }
        printf("%c", seed[position - 1]);
    }
    printf("\n");



    return 0;
}

