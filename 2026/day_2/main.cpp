//
// Created by Kailan on 02/12/2026.
//

#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <array>

static const std::string_view order = "roygbv";

std::size_t total_distance(std::string_view program, char start = 'r')
{
    std::size_t pos = 0;
    std::size_t total = order.find(start);

    for (char c : program)
    {
        std::size_t target = order.find(c);
        if (target == std::string_view::npos) continue;

        std::size_t step =  (target + 6 - pos) % 6;
        if (step == 0) step = 6;

        total += step;
        pos = target;
    }
    return total;
}

std::size_t max_distance(std::string_view program)
{
    std::array<std::size_t, 6> remaining{};
    for (char c : program)
    {
        auto idx = order.find(c);
        if (idx != std::string_view::npos) ++remaining[idx];
    }

    std::size_t pos = 0;
    std::size_t total = 0;
    std::size_t left = 0;
    for (auto n : remaining) left += n;

    while (left > 0)
    {
        std::size_t bestIdx = 0, bestStep = 0;
        for (std::size_t i {0}; i < 6; ++i)
        {
            if (remaining[i] == 0) continue;
            std::size_t step = (i + 6 - pos) % 6;
            if (step == 0) step = 6;
            if (step > bestStep) { bestStep = step; bestIdx = i; }
        }

        total += bestStep;
        --remaining[bestIdx];
        --left;
        pos = bestIdx;
    }
    return total;
}

int main()
{
    std::ifstream input("input");
    std::string program((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    std::cout << max_distance(program) << std::endl;

    return 0;
}
