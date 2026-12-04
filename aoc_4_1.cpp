#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

std::vector<std::string> load_data(const std::string &path)
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);)
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back(); // Windows line endings
        if (line.empty())
            continue;
        lines.emplace_back(line.begin(), line.end());
    }
    return lines;
}

// std::pair<size_t, std::string> min_length_sub(std::string_view input)
size_t min_length_sub(std::string_view input)
{
    for (auto i = 1; i < input.size(); ++i)
    {
        // Use a tempory string and brute repeating
        std::string tmp(i, '?');
        bool valid = true;

        for (auto j = 0; j < input.size(); ++j) {
            if (input[j] == '?')
                continue;

            char c = tmp[j % i];

            // Do we have a entry that is not useful?
            if (c != '?' && c != input[j]) {
                valid = false;
                break;
            }

            // Potential candidate, write it in
            tmp[j % i] = input[j];
        }

        if (valid)
        {
            std::cout << "Min length: " << i << " pattern: " << tmp << std::endl;

            // return { i, tmp };
            return i;
        }
    }

    // Debug, this should never happen with a good data set.
    // throw std::runtime_error("Wierd pattern: " + std::string(input));

    // return { 0, "" };
    return input.size(); // Wait... this IS valid, we simply have the smallest possible
}

int main(int argc, char* argv[])
{
    // const std::string input = "??bg?v??";

    const auto input = load_data("./assets/day4_1_input.txt");

    size_t count{};

    for (auto &s : input) {
        // auto res = min_length_sub(s);
        count += min_length_sub(s);
    }

    std::cout << "Total length count: " << count << std::endl;

    return 0;
}