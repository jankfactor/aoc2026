#include <numeric>
#include <cstdint>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>

using Arr2D = std::vector<std::vector<char>>;

Arr2D grid;

struct V2D
{
    int64_t x;
    int64_t y;

    V2D offset(const V2D &other) { return { x + other.x, y + other.y }; }
};

enum DIR
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

const V2D offsets[4] = { { 0, -1 }, { 0, 1 }, { -1, 0 }, { 1, 0 } };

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
        // if (!line.empty() && line.back() == '\r')
        //     line.pop_back(); // Windows line endings
        // if (line.empty())
        //     continue;
        lines.emplace_back(line.begin(), line.end());
    }
    return lines;
}

void print_grid(Arr2D &grid)
{
    for (auto &y : grid)
    {
        for (auto &x : y)
        {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    }
}

void can_proceed(Arr2D &grid, V2D pos, size_t tally, size_t &total, std::string chain)
{
    size_t count{};
    char n[4];

    if (grid[pos.y][pos.x] == 'S')
    {
        std::cout << "TALLY: " << tally << std::endl;
        std::cout << "PATH: " << chain << std::endl;
        total += tally;
    }

    // Set our position to an # as a no-go area.
    grid[pos.y][pos.x] = '#';

    n[LEFT]  = grid[pos.y][pos.x - 1];
    n[RIGHT] = grid[pos.y][pos.x + 1];
    n[UP]    = grid[pos.y - 1][pos.x];
    n[DOWN]  = grid[pos.y + 1][pos.x];

    const auto charFromDir = [](int i) {
        switch (i) {
            case UP: return 'U';
            case DOWN: return 'D';
            case LEFT: return 'L';
            case RIGHT: return 'R';
            default: return '!';
        };
    };

    for (auto i = 0; i < 4; ++i)
    {
        if (n[i] != '#')
        {
            // print_grid(grid);
            can_proceed(grid, pos.offset(offsets[i]), (tally+1), total, chain.append(1, charFromDir(i)));
        }
    }
}

Arr2D load_grid(std::vector<std::string> &input)
{
    Arr2D tmp;
    auto it = input.begin();
    while ((it != input.end()) && !it->empty())
    {
        tmp.push_back(std::vector<char>(it->begin(), it->end()));
        ++it;
    }

    // Clear out the current grid from the input for the next read.
    while (it != input.end() && it->empty())
    {
        ++it;
    }
    input.erase(input.begin(), it);

    // for (auto &y : tmp)
    // {
    //     for (auto &x : y)
    //     {
    //         std::cout << x << " ";
    //     }
    //     std::cout << std::endl;
    // }

    return tmp;
}

int main()
{
    auto input = load_data("./assets/day10_1_input.txt");

    size_t tally{1};

    // while (!input.empty())
    {
        auto tmp   = load_grid(input);
        size_t total = 0;

        for (auto i = 0; i < tmp[0].size(); ++i) {
            if (tmp[1][i] == '@') {
                std::cout << "KICKING OFF: " << i << std::endl;
                can_proceed(tmp, {i, 1}, 0, total, {});
            }
        }

        std::cout << "GRID TOTAL: " << total << std::endl;

        tally *= total;

        std::cout << "ACCUMULATION TOTAL: " << tally << std::endl;
    }

    return 0;
}
