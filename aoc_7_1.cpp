#include <fstream>
#include <iostream>
#include <stdexcept>
#include <set>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <map>
#include <cmath>
#include <cstdint>
#include <sstream>
#include <string_view>
#include <numeric>
#include <queue>
#include <optional>
#include <unordered_map>

// using std::optional;

enum Status 
{
    Unknown,
    VerifiedPosition,
    OffsetFromPosition,
    BetweenPositions,
};

struct Vec2D
{
    int64_t X = 0, Y = 0;
};

struct Instruction
{
    std::string mInstruction;
    Status mStatus = Unknown;
    std::optional<Vec2D> mPos; // Actual, verified position
    Vec2D mOffset;            // For OffsetFromPosition: offset from mRef1
    std::string mRef1, mRef2; // References to other instructions, string lookups
};

// A name can appear on several lines, so each name keeps every definition it was given.
// The name counts as verified as soon as any one of its definitions is.
std::unordered_map<std::string, std::vector<Instruction>> instructions;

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

// Parses "10606,13707" or "+17,-161" into a Vec2D.
Vec2D parse_vec(const std::string &s)
{
    const auto comma = s.find(',');
    if (comma == std::string::npos)
    {
        throw std::runtime_error("Malformed coordinates: " + s);
    }
    return Vec2D{ std::stoll(s.substr(0, comma)), std::stoll(s.substr(comma + 1)) };
}

void process_input(const std::vector<std::string> &input)
{
    for (const auto &line : input)
    {
        std::istringstream ss(line);
        std::vector<std::string> words;
        for (std::string w; ss >> w;)
            words.push_back(w);

        if (words.size() < 4 || words[1] != "is")
        {
            throw std::runtime_error("Malformed line: " + line);
        }

        Instruction inst;
        inst.mInstruction = line;

        if (words[2] == "at" && words.size() == 4)
        {
            inst.mStatus = VerifiedPosition;
            inst.mPos    = parse_vec(words[3]);
            std::cout << "Found verified position: " << words[3] << std::endl;
        }
        else if (words[2] == "between" && words.size() == 6 && words[4] == "and")
        {
            inst.mStatus = BetweenPositions;
            inst.mRef1   = words[3];
            inst.mRef2   = words[5];
        }
        else if (words.size() == 5 && words[3] == "from")
        {
            inst.mStatus = OffsetFromPosition;
            inst.mOffset = parse_vec(words[2]);
            inst.mRef1   = words[4];
        }
        else
        {
            throw std::runtime_error("Unrecognised line: " + line);
        }

        instructions[words[0]].push_back(std::move(inst));
    }
}

// The position of `name`, if it exists and any of its definitions has been verified.
// A definition read as "at X,Y" is verified from the start, so it always wins.
std::optional<Vec2D> verified_pos(const std::string &name)
{
    auto it = instructions.find(name);
    if (it == instructions.end())
        return std::nullopt;
    for (const auto &inst : it->second)
    {
        if (inst.mStatus == VerifiedPosition)
            return inst.mPos;
    }
    return std::nullopt;
}

// Go through each entry and verify what is known.
// Returns true once `target` is verified. Call repeatedly until it does.
// Throws if a pass verifies nothing new, because further calls would loop forever.
bool verify(const std::string &target)
{
    bool progress = false;

    for (auto &[name, defs] : instructions)
    {
        if (verified_pos(name))
            continue;

        // Use the first definition whose references are now known.
        for (auto &inst : defs)
        {
            if (inst.mStatus == OffsetFromPosition)
            {
                if (auto ref = verified_pos(inst.mRef1))
                {
                    inst.mPos    = Vec2D{ ref->X + inst.mOffset.X, ref->Y + inst.mOffset.Y };
                    inst.mStatus = VerifiedPosition;
                }
            }
            else if (inst.mStatus == BetweenPositions)
            {
                auto a = verified_pos(inst.mRef1);
                auto b = verified_pos(inst.mRef2);
                if (a && b)
                {
                    // Midpoint. Integer division truncates towards zero if the sum is odd.
                    inst.mPos    = Vec2D{ (a->X + b->X) / 2, (a->Y + b->Y) / 2 };
                    inst.mStatus = VerifiedPosition;
                }
            }

            if (inst.mStatus == VerifiedPosition)
            {
                progress = true;
                break;
            }
        }
    }

    if (verified_pos(target))
        return true;

    if (!progress)
    {
        std::string stuck;
        for (const auto &[name, defs] : instructions)
            if (!verified_pos(name))
                stuck += " " + name;
        throw std::runtime_error("Cannot locate " + target + ". Unresolved:" + stuck);
    }

    return false;
}

// Run verify() until `target` is located, then print its position.
void find_and_print(const std::string &target)
{
    while (!verify(target))
    {
        std::cout << "Still verifying..." << std::endl;
    }

    const auto pos = *verified_pos(target);
    std::cout << target << ": " << pos.X << "," << pos.Y << std::endl;
}

int main()
{
    const auto input = load_data("./assets/day7_1_input.txt");
    process_input(input);

    // Part 1
    find_and_print("SHOVEL");

    // Part 2. Positions resolved in part 1 are kept, so this only does the extra work.
    if (instructions.count("X"))
    {
        find_and_print("X");
    }
    else
    {
        std::cout << "X is not defined in the input." << std::endl;
    }

    return 0;
}
