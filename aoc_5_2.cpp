#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unordered_set>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <charconv>
#include <cstdint>
#include <sstream>
#include <string_view>
#include <numeric>
#include <queue>

using Op = std::function<int64_t(int64_t)>;

std::vector<Op> operations;
// const std::string opsInput = "[9] [*9] [/2] [1->9] [oct] [bksp]";
const std::string opsInput = "[5] [*6] [1->9] [oct] [/3] [3] [*7] [bksp] [0->9]";

const auto appendOp = [](auto a, auto b) { return (a * 10) + b; };
const auto multOp   = [](auto a, auto b) { return a * b; };
const auto divOp    = [](auto a, auto b) { return a / b; };
const auto substOp  = [](int64_t value, int64_t a, int64_t b) {
    // Slow, but easily readable
    auto str = std::to_string(value);
    std::replace(str.begin(), str.end(), char('0' + a), char('0' + b));
    return std::stoll(str);
};
const auto octalOp = [](int64_t value) {
    std::ostringstream stream; // Slow but more reliable :/
    stream << std::oct << value;
    return std::stoll(stream.str());
};
const auto trimEndOp = [](auto a) { return a / 10; }; // Decimal hack with ints

void load_operations(std::string_view input)
{
    std::istringstream stream{ std::string(input) };
    std::vector<Op> parsed;

    const auto parseNumber = [](std::string_view text) -> int64_t {
        int64_t value{};
        const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
        if (error != std::errc{} || end != text.data() + text.size() || value < 0)
        {
            throw std::invalid_argument("Invalid operation operand: " + std::string(text));
        }
        return value;
    };

    for (std::string token; stream >> token;)
    {
        if (token.size() < 3 || token.front() != '[' || token.back() != ']')
        {
            throw std::invalid_argument("Invalid operation: " + token);
        }
        const auto body = std::string_view(token).substr(1, token.size() - 2);

        if (body == "oct")
        {
            parsed.emplace_back(octalOp);
            std::cout << "Found OCT for " << token << std::endl;
        }
        else if (body == "bksp")
        {
            parsed.emplace_back(trimEndOp);
            std::cout << "Found BKSP for " << token << std::endl;
        }
        else if (body.front() == '*' || body.front() == '/')
        {
            const auto operand = parseNumber(body.substr(1));
            if (body.front() == '*')
            {
                parsed.emplace_back([operand](int64_t value) { return multOp(value, operand); });
                std::cout << "Found MULT for " << token << std::endl;
            }
            else
            {
                if (operand == 0)
                {
                    throw std::invalid_argument("Division by zero: " + token);
                }
                parsed.emplace_back([operand](int64_t value) { return divOp(value, operand); });
                std::cout << "Found DIV for " << token << std::endl;
            }
        }
        else if (const auto pos = body.find("->"); pos != std::string_view::npos)
        {
            const auto from = parseNumber(body.substr(0, pos));
            const auto to   = parseNumber(body.substr(pos + 2));
            if (pos != 1 || body.size() != 4 || from > 9 || to > 9)
            {
                throw std::invalid_argument("Substitution requires single digits: " + token);
            }
            parsed.emplace_back([from, to](int64_t value) { return substOp(value, from, to); });
            std::cout << "Found SUBSTITUTION for " << token << std::endl;
        }
        else
        {
            const auto digit = parseNumber(body);
            if (body.size() != 1 || digit > 9)
            {
                throw std::invalid_argument("Append requires a single digit: " + token);
            }
            parsed.emplace_back([digit](int64_t value) { return appendOp(value, digit); });
            std::cout << "Found APPEND for " << token << std::endl;
        }
    }

    operations.insert(operations.end(), parsed.begin(), parsed.end());
}

int main()
{

    load_operations(opsInput);

    constexpr int64_t maxVal = 9999;

    std::unordered_set<int64_t> results{ 0 };
    std::queue<int64_t> pending;
    pending.push(0);

    while (!pending.empty())
    {
        const auto val = pending.front(); // Starts with 0
        pending.pop();

        for (auto &op : operations)
        {
            const auto potential = op(val); // What would next one be?;

            if (potential < 0 || potential > maxVal)
            {
                continue;
            }

            // Is this a new value we haven't seen before? 
            const auto [it, inserted] = results.insert(potential);
            if (inserted)
            {
                pending.push(potential);
            }
        }
    }

    std::vector<int64_t> sorted(results.begin(), results.end());
    std::ranges::sort(sorted);

    for (const auto value : sorted)
    {
        std::cout << value << '\n';
    }

    auto sum = std::accumulate(results.begin(), results.end(), 0LL);
    std::cout << "Total: " << sum << std::endl;

    return 0;
}
