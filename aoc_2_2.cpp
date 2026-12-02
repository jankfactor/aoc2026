#include <fstream>
#include <iostream>
#include <ranges>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

using std::string_view;

constexpr string_view repeater = "roygbv";
// std::string sequence = "rybryb";
std::string sequence = "gogvbvbrgbbrrovogvgovgoboobbooogrvogoovbgvvrbbgbgoovrbbvgobgrgbgrvorbovvbbbbbvobgrovoggbvogbgvggggorovbggbogovrrrogvbroovgvoobbgbgoobbggvbgoooggooboobgoorrrovobgbrvogvoggrbogrbovboooborvggvovrbobvooobvbgorobrbgvgobbogbbvvbooobooggobggobovoogvogobobbggbbbbobbbvboovrobrrvgovgrggobvvobrbvvvorbobvoboovrgrobvvoobvbrrbobvooobobovobrovobvvrbbbgvbbrvrovbobgrgvovoobrovrboogggvbboobbvgbbobrvvvorgooogbbggbbrggovgbrrvvrboggbbrbrrvovrbggogvvvvooogobovvggvrboggrgbrbogrvggbbbbbrroogobbgbovrbovovbboggboborbvrvrbgoobbbbobrbvvvgvrbvrvrgbvoobvvvvvbgvbbvbobvgbgvoroborrborrbrbgvobgobrborogbovrorgvgobogvrbvgvbbvgbvorogvobbggbrogooboobrgrbovvbbovgbbrrbgogoorrgbvovvogovogvbggggbbbvogobbgoorbvgvbvrvbbrgggbbrgvoovvgobbbvbogbvbovrgooboogvvbrbovoggrbooogrorgogbrgorrrorvovoovovoogrbgbgvbbbvrvgvobbbvrbgobboovrgvbooooovgboorogbbbbrrvgvgovbogroggbooorvvooovbboobrbbvoobrgbobovvvobooboogbrvvbbbrogrbobrggvborbbogboovoovbovrrobgovgbbbbrbvgrroobovbbrrboorvogobvoovrbbobbgbovbogbgovbrobrgooogrgrbrvvvgobbggorggvrobvgbbvvooogoovrbbvoogvooorv";

int main(int argc, char* argv[])
{
    auto mid = sequence.begin();
    const auto n = repeater.size();
    for (std::size_t i = 0; i < n; ++i)
    {
        char ch = repeater[(n - i) % n];
        mid = std::partition(mid, sequence.end(), [ch](char c) { return c == ch; });
    }

    auto cycle = std::views::repeat(repeater) | std::views::join;
    auto it = cycle.begin();
    size_t count{};
    for (char s : sequence) {
        for(;;)
        {
            ++it;
            ++count;
            std::cout << *it << ",";
            if (*it == s)
                break;
        }
    }

    std::cout << std::endl;
    std::cout << sequence << std::endl;
    std::cout << "Total movement: " << count << std::endl;

    return 0;
}