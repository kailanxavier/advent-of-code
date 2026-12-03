#include <iostream>

#include <vector>
#include <numeric>

#include <fstream>

static std::size_t squareCounter(const std::vector<std::string>& g)
{
    const std::size_t H = g.size(), W = g[0].size();
    std::size_t count = 0;

    for (std::size_t r{ 0 }; r < H; r++)
        for (std::size_t c{ 0 }; c < W; c++) {
            if (g[r][c] != '#') continue; // early out, O(n^2) (maybe), genius

            for (std::size_t k{ 1 }; r + k < H && c + k < W; k++)
                if (g[r][c + k] == '#' && g[r + k][c] == '#' && g[r + k][c + k] == '#')
                    count++;
        }

    return count;
}

int main()
{
    std::ifstream input("input");
    std::string string;
    if (!input.is_open())
        std::cerr << "Failed to open input." << std::endl;

    std::vector<std::string> trees;

    while (input >> string) {
        trees.push_back(string);
    }

    std::cout << "Square count: " << squareCounter(trees) << std::endl;

    return 0;
}

