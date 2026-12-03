#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <chrono>

// char dataset[5][5] = {
// // {'#','.','#','#','#'},
// // {'.','#','#','.','#'},
// // {'#','#','.','#','#'},
// // {'.','#','.','#','.'},
// // {'.','#','#','.','#'},
// {'#','#','#','#','#'},
// {'#','#','#','#','#'},
// {'#','#','#','#','#'},
// {'#','#','#','#','#'},
// {'#','#','#','#','#'},

// };

std::vector<std::vector<char>> load_data(const std::string &path)
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::vector<std::vector<char>> grid;
    for (std::string line; std::getline(file, line);)
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back(); // Windows line endings
        if (line.empty())
            continue;
        if (!grid.empty() && line.size() != grid[0].size())
        {
            throw std::runtime_error("Ragged row in file: " + path);
        }
        grid.emplace_back(line.begin(), line.end());
    }
    return grid;
}

int main(int argc, char *argv[])
{
    const auto grid   = load_data(argc > 1 ? argv[1] : "./assets/day3_1_input.txt");
    const auto height = grid.size();
    const auto width  = grid.empty() ? 0 : grid[0].size();

    size_t count{};

    const auto t1 = std::chrono::high_resolution_clock::now();

    for (size_t y = 0; y < height; ++y) // Top to bottom
    {
        for (size_t x = 0; x < width; ++x) // Left to right
        {
            if (grid[y][x] != '#')
                continue; // Look for a TL corner

            for (auto x2 = x + 1; x2 < width; ++x2) // Look for TR corner
            {
                const auto testLine = y + (x2 - x); // We now need to look DOWN
                if (grid[y][x2] == '#' && testLine < height && grid[testLine][x] == '#' && grid[testLine][x2] == '#')
                {
                    count++;
                }
            }
        }
    }

    // std::cout << "Found " << count << " squares." << std::endl;
    const auto uniform_squares = count;
    // Rotated check involves pythagoras. We can assume TL to be at the top, and just deal
    // with the next clockwise vert 2. Get DX/DY and then check the reciprocals against bounds.

    for (size_t y = 0; y < height; ++y) // Top to bottom
    {
        for (size_t x = 0; x < width; ++x) // Left to right
        {
            if (grid[y][x] != '#')
                continue; // Look for a TL corner

            for (auto y2 = y + 1; y2 < height; ++y2)
            {
                // Start from the next line
                for (auto x2 = x + 1; x2 < width; ++x2) // Look for clockwise next corner
                {
                    if (grid[y2][x2] != '#')
                        continue; // Look for a TR corner

                    // Potential candidate. Get DX and DY and see if the other 2 verts are in bounds
                    const auto DX = x2 - x;
                    const auto DY = y2 - y;

                    if ((y2 + DX) >= height) // V2 off the bottom
                        continue;

                    if (x < DY) // Out of bounds. size_t so can't test negative here. 
                        continue;

                    // See if V2 and V3 have values
                    if (grid[y2 + DX][x2 - DY] == '#' && grid[y + DX][x - DY] == '#')
                    {
                        count++;
                        // std::cout << "At " << x << ", " << y << std::endl;
                        // std::cout << "Found rotated square! " << DX << ", " << DY << " " << std::endl;
                    }
                }
            }
        }
    }

    auto elapsed = std::chrono::high_resolution_clock::now() - t1;

    std::cout << "Found " << (count - uniform_squares) << " rotated squares." << std::endl;
    std::cout << "Found " << count << " in total." << std::endl;

    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed);
    elapsed -= ms;
    const auto us = std::chrono::duration_cast<std::chrono::microseconds>(elapsed);
    elapsed -= us;
    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed);
    std::cout << "Took " << ms.count() << "ms " << us.count() << "us " << ns.count() << "ns" << std::endl;

    return 0;
}
