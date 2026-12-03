#include <iostream>

#include <vector>
#include <numeric>

#include <fstream>
#include <bitset>
#include <array>

static std::size_t diabolicalSquareCounter(const std::vector<std::string>& g)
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

// maybe this was the diabolical one all along
// all that for what? O(n^3/64)?
constexpr std::size_t N = 141;
constexpr std::size_t Words = ( N + 63 ) / 64;
using Row = std::array<uint64_t, Words>;

static std::size_t coolSquareCounter(const std::vector<Row>& rows)
{
    std::size_t count = 0;
    for (std::size_t k{ 1 }; k < N; ++k)
    {
        const std::size_t ws = k / 64, bs = k % 64;
        const std::size_t used = ( N - k + 63 ) / 64;

        for (std::size_t r{ 0 }; r + k < N; ++r)
        {
            const Row& a = rows[r];
            const Row& b = rows[r + k];

            for (std::size_t i{ 0 }; i < used; ++i)
            {
                const std::size_t j = i + ws;
                uint64_t shifted = ( a[j] & b[j] ) >> bs;
                if (bs && j + 1 < Words)
                    shifted |= ( a[j + 1] & b[j + 1] ) << ( 64 - bs );

                count += std::popcount(a[i] & b[i] & shifted);
            }
        }
    }
    return count;
}

static std::vector<Row> toRows(const std::vector<std::string>& trees)
{
    if (trees.size() != N)
        throw std::runtime_error("Map height doesn't match N");

    std::vector<Row> rows(N);

    for (int r = 0; r < N; ++r) {
        if (trees[r].size() != N)
            throw std::runtime_error("Map width doesn't match N");

        for (int c = 0; c < N; ++c)
            if (trees[r][c] == '#')
                rows[r][c / 64] |= uint64_t{1} << (c % 64);
    }

    return rows;
}

#include <chrono>

int main()
{
    using namespace std::chrono;

    std::ifstream input("input");
    std::string string;
    if (!input.is_open()) {
        std::cerr << "Failed to open input." << std::endl;
        return -1;
    }

    std::vector<std::string> trees;

    while (input >> string) {
        trees.push_back(string);
    }

    std::vector<Row> rows = toRows(trees);

    auto t0 = steady_clock::now();
    std::size_t cCount = coolSquareCounter(rows);
    auto t1 = steady_clock::now();
    std::size_t dCount = diabolicalSquareCounter(trees);
    auto t2 = steady_clock::now();

    std::cout << "cool bitset counter gives: " << cCount <<
        "\t\t(took: " << duration_cast<microseconds>(t1 - t0) << ")" << std::endl;
    std::cout << "diabolical counter gives: " << dCount <<
        "\t\t(took: " << duration_cast<microseconds>(t2 - t1) << ")" << std::endl;

    // sometimes the bitset version is *ALMOST* 200 microseconds faster, sometimes it is not
    // same data, cold cache?

    return 0;
}

