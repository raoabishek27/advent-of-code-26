/* Day 1: Dusty Shed */
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
    /* part 1 */
    std::unordered_map<int, int> counts;
    for (int id; std::cin >> id;) ++counts[id];

    std::vector<std::pair<int, int>> ranked;
    for (auto [id, count] : counts) ranked.emplace_back(count, id);
    if (ranked.size() < 3) return EXIT_FAILURE;
    std::partial_sort(ranked.begin(), ranked.begin() + 3, ranked.end(), std::greater<>{});

    std::cout << ranked[0].second * ranked[1].second * ranked[2].second << std::endl;

    /* part 2 */
    std::partial_sort(ranked.begin(), ranked.begin() + 3, ranked.end(), std::less<>{});

    std::cout << ranked[0].second * ranked[1].second * ranked[2].second << std::endl;

    return EXIT_SUCCESS;
}
