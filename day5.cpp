/* Day 5: Rhythmic Factory */
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

constexpr int limit = 10000; // special for part 2

int press(int value, const std::string& button) {
    if (button.front() == '*') return value * std::stoi(button.substr(1));
    if (button.front() == '/') return value / std::stoi(button.substr(1));
    if (button == "bksp") return value / 10;
    if (button == "oct") {
        std::ostringstream octal;
        octal << std::oct << value;
        return std::stoi(octal.str());
    }

    std::string digits = std::to_string(value);
    const std::size_t arrow = button.find("->");
    if (arrow == std::string::npos) return std::stoi(digits + button);

    /* this is [A->B] case */
    const std::string from = button.substr(0, arrow);
    const std::string to = button.substr(arrow + 2);
    for (std::size_t pos = digits.find(from); pos != std::string::npos; pos = digits.find(from, pos + to.size()))
        digits.replace(pos, from.size(), to);
    return std::stoi(digits);
}

int main() {
    std::vector<std::string> buttons;
    for (std::string label; std::cin >> label;) {
        if (label.size() < 3 || label.front() != '[' || label.back() != ']') return EXIT_FAILURE;
        buttons.push_back(label.substr(1, label.size() - 2));
    }

    /* part 1 */
    {
        std::unordered_set<int> seen{0};
        std::vector<int> frontier{0};
        int total = 0;
        for (int presses = 0; presses < 3; ++presses) {
            std::vector<int> next;
            for (int value : frontier) {
                for (const auto& button : buttons) {
                    const int result = press(value, button);
                    if (seen.insert(result).second) {
                        total += result;
                        next.push_back(result);
                    }
                }
            }
            frontier.swap(next);
        }

        std::cout << total << std::endl;
    }

    /* part 2 */
    {
        bool seen[limit]{true};
        std::queue<int> pending;
        pending.push(0);
        int total = 0;
        while (!pending.empty()) {
            const int value = pending.front();
            pending.pop();
            for (const auto& button : buttons) {
                const int result = press(value, button);
                if (result >= limit || seen[result]) continue;
                seen[result] = true;
                pending.push(result);
                total += result;
            }
        }
        std::cout << total << std::endl;
    }

    return EXIT_SUCCESS;
}
