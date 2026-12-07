/* Day 6: Obscured Airfield */
#include <cstdlib>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>

int main() {
    std::unordered_map<int, std::unordered_set<int>> neighbors;
    for (std::string line; std::getline(std::cin, line);) {
        std::istringstream wires(line);
        int light;
        if (!(wires >> light)) continue;

        std::unordered_set<int>& connected = neighbors[light];
        char separator;
        for (int other; wires >> separator >> other;) {
            connected.insert(other);
            neighbors[other].insert(light);
        }
    }

    /* part 1 */
    std::queue<int> pending;
    std::unordered_set<int> seen;
    for (const auto& [light, connected] : neighbors) {
        /* queue up the corners first */
        if (connected.size() <= 2) {
            pending.push(light);
            seen.insert(light);
        }
    }
    if (pending.empty()) return EXIT_FAILURE;

    /* BFS to the middle */
    int middle = 0;
    while (!pending.empty()) {
        middle = pending.front();
        pending.pop();
        for (int other : neighbors.at(middle)) {
            if (seen.insert(other).second) pending.push(other);
        }
    }

    std::cout << middle << std::endl;

    return EXIT_SUCCESS;
}
