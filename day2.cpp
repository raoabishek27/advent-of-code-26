/* Day 2: Fulminating Farmland */
#include <cstdlib>
#include <iostream>
#include <string_view>
#include <utility>
#include <vector>

constexpr std::string_view colors = "roygbv";
constexpr int order[] = {0, 5, 4, 3, 2, 1}; // special for part 2

int distance(int from, int to) {
    return to - from + (to <= from ? 6 : 0);
}

int main() {
    std::vector<int> program;
    for (char color; std::cin >> color;) {
        const auto index = colors.find(color);
        if (index == std::string_view::npos) return EXIT_FAILURE;
        program.push_back(static_cast<int>(index));
    }

    /* part 1 */
    {
        int total = 0;
        int current = 0;
        for (int next : program)
            total += distance(std::exchange(current, next), next);
        std::cout << total << std::endl;
    }

    /* part 2 */
    {
        int counts[6]{};
        for (int color : program) ++counts[color];

        int total = 0;
        int current = 0;
        for (int next : order) {
            if (counts[next] == 0) continue;
            total += 6 * (counts[next] - 1) + distance(std::exchange(current, next), next);
        }
        std::cout << total << std::endl;
    }

    return EXIT_SUCCESS;
}
