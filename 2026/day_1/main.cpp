//
// Created by Kailan on 02/12/2026.
//

#include <iostream>
#include <type_traits>
#include <algorithm>
#include <unordered_map>
#include <vector>

#include <filesystem>
#include <fstream>

std::string input = "input";

// Gets the top k elements
template <typename T, typename Compare>
std::vector<std::pair<T, std::size_t>> select_by_count(const std::vector<T>& items, std::size_t k, Compare cmp)
{
    std::unordered_map<T, std::size_t> counts;
    counts.reserve(items.size());
    for (const auto& item : items)
        ++counts[item];

    std::vector<std::pair<T, std::size_t>> entries(counts.begin(), counts.end());
    k = std::min(k, entries.size());

    std::partial_sort(entries.begin(), entries.begin() + k, entries.end(),
        [&](const auto& a, const auto& b) { return cmp(a.second, b.second); });

    entries.resize(k);
    return entries;
}

template <typename T>
auto most_common(const std::vector<T>& items, std::size_t k)
{ return select_by_count<T>(items, k, std::greater<>{} ); }

template <typename T>
auto least_common(const std::vector<T>& items, std::size_t k)
{ return select_by_count<T>(items, k, std::less<>{} ); }

int main()
{
    std::ifstream file(input);
    std::string obj;
    std::vector<int> nums;

    if (!file.is_open())
        std::cerr << "Could not open " << input << std::endl;

    while (file >> obj)
        nums.push_back(std::stoi(obj));

    {
        auto most_common_input = most_common(nums, 3);
        int counter = 1;
        std::cout << "most common: \n";
        for (const auto& m : most_common_input)
        {
            counter *= m.first;
            std::cout << "num: " << m.first << "\tappears: " << m.second << std::endl;
        }
        std::cout << "result: " << counter << std::endl;
    }

    {
        auto least_common_input = least_common(nums, 3);
        int counter = 1;
        for (const auto& m : least_common_input)
        {
            counter *= m.first;
            std::cout << "num: " << m.first << "\tappears: " << m.second << std::endl;
        }
        std::cout << "result: " << counter << std::endl;
    }

    return 0;
}
