#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

void load_integers(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::unordered_map<int, std::size_t> counts;
    for (int value; file >> value;) {
        ++counts[value];
    }

    if (!file.eof()) {
        throw std::runtime_error("Invalid integer in file: " + path);
    }

    std::vector<std::pair<int, std::size_t>> ranked(counts.cbegin(), counts.cend());

    std::ranges::sort(ranked, [](const auto& a, const auto& b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
    });

    for (const auto& [value, count] : ranked)
    {
        std::cout << value << " appears " << count << " times" << std::endl;
    }

    if (ranked.size() > 3)
    {
        std::cout << "Final: " << (ranked.at(0).first * ranked.at(1).first * ranked.at(2).first ) << std::endl;

        const auto s = ranked.size() - 1;

        std::cout << "Least: " << (ranked.at(s).first * ranked.at(s - 1).first * ranked.at(s - 2).first ) << std::endl;
    }
}

int main(int argc, char* argv[])
{
    load_integers("./day_1_input.txt");

    return 0;
}