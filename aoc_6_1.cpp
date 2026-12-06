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

// using std::optional;

constexpr int MAX_SIBLINGS = 4;

struct Node
{
    int id;
    std::vector<int> siblings;
    int distance = -1;
};

std::map<int, Node> nodes; // keyed by Node::id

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

Node process_input(std::string_view input)
{
    std::vector<char> inChars(input.rbegin(), input.rend());

    Node n{};

    auto pos = input.find('-');
    if (pos == std::string_view::npos)
    {
        throw std::runtime_error("Malformed entry: " + std::string(input));
    }
    const auto prefix = input.substr(0, pos);
    auto suffix       = input.substr(pos + 1);

    n.id = std::stoi(std::string(prefix));

    while (true)
    {
        pos = suffix.find(',');
        if (pos == std::string_view::npos)
        {
            if (!suffix.empty())
            {
                auto last = std::stoi(std::string(suffix));
                n.siblings.push_back(last);
                break;
            }
        }
        auto preceding = std::stoi(std::string(suffix.substr(0, pos)));
        n.siblings.push_back(preceding);
        suffix = suffix.substr(pos + 1);
    }

    return n;
}

void print_nodes()
{
    for (auto &[id, n] : nodes)
    {
        std::cout << "N: " << id << " - ";
        for (auto &v : n.siblings)
        {
            std::cout << v << ", ";
        }

        std::cout << std::endl;
    }
}

// Breadth-first search: number of steps from startId to every reachable node.
std::map<int, int> distances_from(int startId)
{
    std::map<int, int> dist{ { startId, 0 } };
    std::queue<int> q;
    q.push(startId);

    while (!q.empty())
    {
        const int cur = q.front();
        q.pop();
        for (int s : nodes.at(cur).siblings)
        {
            if (dist.count(s))
                continue;
            dist[s] = dist[cur] + 1;
            q.push(s);
        }
    }
    return dist;
}

int main()
{
    const auto input = load_data("./assets/day6_1_input.txt");

    for (auto &s : input)
    {
        auto n = process_input(s);
        nodes.emplace(n.id, std::move(n));
    }

    std::map<int, std::set<int>> links;

    for (const auto &[id, n] : nodes)
    {
        links[id]; // make sure the node exists even with no siblings
        for (int s : n.siblings)
        {
            links[id].insert(s);
            links[s].insert(id); // the reciprocal link
        }
    }

    nodes.clear();
    for (const auto &[id, sibs] : links)
    {
        nodes.emplace(id, Node{ id, { sibs.begin(), sibs.end() } });
    }

    // print_nodes();


    std::cout << "Total: " << nodes.size() << std::endl;

    // If this is a square, then we should ahve a valid square root.
    const auto root = static_cast<int>(std::sqrt(nodes.size()));
    if ((root * root) != nodes.size()) {
        throw std::runtime_error("This does not appear to be a square. Data incomplete.");
    }

    std::vector<std::vector<int>> grid;
    grid.assign(root, std::vector<int>(root, -1)); // initialise all to -1

    auto middle = (root / 2); // works as halfway index;

    std::cout << "\nMiddle index: " << middle << std::endl;


    // Find the corners
    std::vector<int> corners;
    for (const auto &[id, n] : nodes)
    {
        if (n.siblings.size() == 2)
            corners.push_back(id);
    }

    if (corners.size() != 4)
    {
        throw std::runtime_error("Expected 4 corners, found " + std::to_string(corners.size()));
    }

    // Keep only the nodes that are exactly `target` steps from every corner.
    const int target = root - 1; // N - 1 seems to be the zig-zag walk distance
    std::vector<int> candidates;
    for (const auto &[id, n] : nodes)
        candidates.push_back(id);

    for (int c : corners)
    {
        const auto dist = distances_from(c);
        candidates.erase(std::remove_if(candidates.begin(), candidates.end(),
                                        [&](int id) {
                                            auto it = dist.find(id);
                                            return it == dist.end() || it->second != target;
                                        }),
                         candidates.end());
    }

    std::cout << "Candidates: ";
    for (int id : candidates)
        std::cout << id << " ";
    std::cout << std::endl;

    
    //auto currentNodeIterator = corner_it;
    // auto currentNode = nodes[corner_it->second.id];
    // auto nextNode = nodes[corner_it->second.siblings[0]]; // either side will do

    // // All interior points along an edge will have 3 nodes
    // bool foundNext = true;
    // auto nextOffset = 0;
    // while (foundNext && nextOffset < middle) {
    //     foundNext = false;
    //     for (auto &s : nextNode.siblings) {
    //         if (s != currentNode.id && nodes[s].siblings.size() == 3) {
    //             std::cout << "Interior id: " << s << ", ";
    //             currentNode = nextNode;
    //             nextNode = nodes[s];
    //             foundNext = true;
    //             ++nextOffset;
    //             break;
    //         }
    //     }
    // }

    // Halfway along the edge, let's go south, counting where we've been. 

    
    // In theory, we can now walk halfway along from any corner, and the the same amount 
    // along 4-node 

    return 0;
}
