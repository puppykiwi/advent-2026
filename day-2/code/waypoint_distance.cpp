#include <array>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <istream>
#include <string_view>

namespace {

constexpr std::string_view kWaypoints = "ROYGBV";
constexpr std::uint64_t kWaypointCount = kWaypoints.size();
constexpr std::uint64_t kRepeatPenalty = kWaypointCount;

int waypoint_index(unsigned char ch) {
    const char upper = static_cast<char>(std::toupper(ch));
    const std::size_t idx = kWaypoints.find(upper);
    return idx == std::string_view::npos ? -1 : static_cast<int>(idx);
}

bool compute_total_distance(std::istream& in, std::uint64_t& total_distance) {
    int current_pos = 0;  // Start at 'R' (index 0)
    total_distance = 0;

    std::array<char, 65536> buffer{};
    std::uint64_t offset = 0;

    while (in.read(buffer.data(), static_cast<std::streamsize>(buffer.size())) || in.gcount() > 0) {
        const std::streamsize count = in.gcount();
        for (std::streamsize i = 0; i < count; ++i) {
            const unsigned char ch = static_cast<unsigned char>(buffer[static_cast<std::size_t>(i)]);
            ++offset;

            if (std::isspace(ch)) {
                continue;
            }

            const int target_pos = waypoint_index(ch);
            if (target_pos < 0) {
                std::cerr << "Error: invalid waypoint '" << static_cast<char>(ch)
                          << "' at byte " << offset << '\n';
                return false;
            }

            if (target_pos == current_pos) {
                total_distance += kRepeatPenalty;
            } else {
                const int diff = target_pos - current_pos;
                const std::uint64_t step = static_cast<std::uint64_t>(
                    diff >= 0 ? diff : diff + static_cast<int>(kWaypointCount));
                total_distance += step;
            }

            current_pos = target_pos;
        }
    }

    if (in.bad()) {
        std::cerr << "Error: failed while reading input stream\n";
        return false;
    }

    return true;
}

}



int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << (argc > 0 ? argv[0] : "waypoint_distance") << " <input_file>\n";
        return 1;
    }

    std::uint64_t total_distance = 0;
    const std::string_view input_arg(argv[1]);

    if (input_arg == "-") {
        if (!compute_total_distance(std::cin, total_distance)) {
            return 1;
        }
    } else {
        std::ifstream file(argv[1], std::ios::binary);
        if (!file) {
            std::cerr << "Error: could not open file '" << argv[1] << "'\n";
            return 1;
        }
        if (!compute_total_distance(file, total_distance)) {
            return 1;
        }
    }

    std::cout << "Total distance covered: " << total_distance << '\n';
    return 0;
}
