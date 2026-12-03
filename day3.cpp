/* Day 3: Foggy Forest */
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::vector<std::string> grid;
    for (std::string row; std::cin >> row;) {
        if (!grid.empty() && row.size() != grid.front().size()) return EXIT_FAILURE;
        grid.push_back(row);
    }

    /* part 1 */
    {
        int total = 0;
        for (std::size_t row = 0; row < grid.size(); ++row) {
            for (std::size_t col = 0; col < grid[row].size(); ++col) {
                if (grid[row][col] != '#') continue;
                /* each square is counted by its upper left corner */
                for (std::size_t side = 1; row + side < grid.size() && col + side < grid[row].size(); ++side) {
                    if (grid[row][col + side] == '#' &&
                        grid[row + side][col] == '#' && grid[row + side][col + side] == '#')
                        ++total;
                }
            }
        }

        std::cout << total << std::endl;
    }

    /* part 2 */
    {
        std::vector<std::pair<std::size_t, std::size_t>> trees;
        for (std::size_t row = 0; row < grid.size(); ++row) {
            for (std::size_t col = 0; col < grid[row].size(); ++col) {
                if (grid[row][col] == '#') trees.emplace_back(row, col);
            }
        }

        int total = 0;
        for (std::size_t i = 0; i < trees.size(); ++i) {
            const auto [row, col] = trees[i];
            for (std::size_t j = i + 1; j < trees.size(); ++j) {
                const auto [nextRow, nextCol] = trees[j];
                /* we are looking for an upper right corner, rotated at most 90deg CW */
                if (nextCol <= col) continue;
                const std::size_t drow = nextRow - row;
                const std::size_t dcol = nextCol - col;

                /* two (upper-right) corners uniquely define the others */
                if (drow > col || nextRow + dcol >= grid.size()) continue;
                if (grid[row + dcol][col - drow] == '#' &&
                    grid[nextRow + dcol][nextCol - drow] == '#')
                    ++total;
            }
        }
        std::cout << total << std::endl;
    }

    return EXIT_SUCCESS;
}
