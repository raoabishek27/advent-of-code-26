/* Day 8: Word Pass */
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>

constexpr long protocolOffset = 100000000000000L; // special for part 2

long triangular(long step) {
    /* represents the sum of integers up to and including step */
    return step * (step + 1) / 2;
}

long inv_triangular(long appended) {
    /* returns the lowest integer st triangular(step) > appended */
    /* unfortunately, i did not derive this myself */
    long step = static_cast<long>((std::sqrt(8.0L * appended + 1) - 1) / 2) + 1;
    while (triangular(step - 1) > appended) --step;
    while (triangular(step) <= appended) ++step;
    return step;
}

char letterAt(const std::string& seed, long index) {
    while (index >= static_cast<long>(seed.size())) {
        /* adjusted index */
        const long appended = index - seed.size();
        const long step = inv_triangular(appended);

        /* jump backwards */
        const long offset = appended - triangular(step - 1);
        index = 2 * (step - 1) - offset;
    }
    return seed[index];
}

int main() {
    std::string first, second, seed;
    std::size_t start, length;
    if (!(std::cin >> first >> seed) || first != "Seed:") return EXIT_FAILURE;
    if (!(std::cin >> first >> second >> start) || first != "Password" || second != "start:")
        return EXIT_FAILURE;
    if (!(std::cin >> first >> second >> length) || first != "Password" || second != "length:")
        return EXIT_FAILURE;

    /* part 1 */
    const std::size_t end = start - 1 + length;
    std::string sequence = seed;
    sequence.reserve(end);
    for (std::size_t step = 1; sequence.size() < end; ++step) {
        const std::size_t last = 2 * step - 2;
        if (last >= sequence.size()) return EXIT_FAILURE;
        for (std::size_t i = 0; i < step && sequence.size() < end; ++i)
            sequence.push_back(sequence[last - i]);
    }

    std::cout << sequence.substr(start - 1, length) << std::endl;

    /* part 2 */
    std::string password;
    password.reserve(length);
    for (std::size_t i = 0; i < length; ++i)
        password.push_back(letterAt(seed, protocolOffset + start - 1 + i));

    std::cout << password << std::endl;

    return EXIT_SUCCESS;
}
