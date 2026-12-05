/* Day 4: Perilous Pier */
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>

std::size_t shortest(const std::string& barcode) {
    std::string pattern;
    for (std::size_t length = 1; length < barcode.size(); ++length) {
        pattern.assign(length, '?');
        std::size_t pos;
        for (pos = 0; pos < barcode.size(); ++pos) {
            if (barcode[pos] == '?') continue;

            char& slot = pattern[pos % length];
            if (slot != '?' && slot != barcode[pos]) {
                break;
            }
            slot = barcode[pos];
        }
        if (pos == barcode.size()) return length;
    }
    return barcode.size();
}

int main() {
    /* part 1 */
    std::size_t total = 0;
    std::string combined;
    for (std::string barcode; std::cin >> barcode;) {
        total += shortest(barcode);
        combined += barcode;
    }
    std::cout << total << std::endl;

    /* part 2 */

    std::cout << shortest(combined) << std::endl;

    return EXIT_SUCCESS;
}
