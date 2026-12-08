/* Day 7: Lava Flows */
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <variant>

/* quite the trichotomy */
struct Position { int x = 0; int y = 0; };
struct Offset { Position delta; std::string from; };
struct Between { std::string from; std::string to; };

using Location = std::variant<Position, Offset, Between>;

bool readLocations(std::istream& source, std::unordered_map<std::string, Location>& locations) {
    for (std::string line; std::getline(source, line);) {
        std::istringstream input(line);
        std::string name, verb, third;
        if (!(input >> name)) continue;
        if (!(input >> verb >> third) || verb != "is") return false;

        Location& location = locations[name];
        if (third == "between") {
            Between between;
            std::string conjunction;
            if (!(input >> between.from >> conjunction >> between.to) || conjunction != "and")
                return false;
            location = between;
            continue;
        }

        /* this format stinks */
        std::istringstream offset(third);
        std::istream& point = third == "at" ? input : offset;
        Position coordinates;
        char comma;
        if (!(point >> coordinates.x >> comma >> coordinates.y) || comma != ',') return false;

        if (third == "at") {
            location = coordinates;
        } else {
            std::string preposition, from;
            if (!(input >> preposition >> from) || preposition != "from") return false;
            location = Offset{coordinates, from};
        }
    }

    return !source.bad();
}

Position resolve(std::unordered_map<std::string, Location>& locations, const std::string& name) {
    Location& location = locations.at(name);
    if (const Position* coordinates = std::get_if<Position>(&location)) return *coordinates;

    Position result;
    if (const Offset* offset = std::get_if<Offset>(&location)) {
        const Position base = resolve(locations, offset->from);
        result = {base.x + offset->delta.x, base.y + offset->delta.y};
    } else {
        const Between& between = std::get<Between>(location);
        const Position from = resolve(locations, between.from);
        const Position to = resolve(locations, between.to);
        result = {std::midpoint(from.x, to.x), std::midpoint(from.y, to.y)};
    }
    location = result;
    return result;
}

int main() {
    std::unordered_map<std::string, Location> locations;
    if (!readLocations(std::cin, locations)) return EXIT_FAILURE;

    /* part 1 */
    const std::string target = "SHOVEL";
    if (!locations.contains(target)) return EXIT_FAILURE;
    const Position shovel = resolve(locations, target);
    std::cout << shovel.x << ',' << shovel.y << std::endl;
    return EXIT_SUCCESS;
}
