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

int waypoint_index(unsigned char ch) {
    const char upper = static_cast<char>(std::toupper(ch));
    const std::size_t idx = kWaypoints.find(upper);
    return idx == std::string_view::npos ? -1 : static_cast<int>(idx);
}

bool compute_max_distance(std::istream& in, std::uint64_t& max_distance) {
    std::array<std::uint64_t, kWaypointCount> counts{};
    std::uint64_t total_count = 0;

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

            const int idx = waypoint_index(ch);
            if (idx < 0) {
                std::cerr << "Error: invalid waypoint '" << static_cast<char>(ch)
                          << "' at byte " << offset << '\n';
                return false;
            }

            ++counts[static_cast<std::size_t>(idx)];
            ++total_count;
        }
    }

    if (in.bad()) {
        std::cerr << "Error: failed while reading input stream\n";
        return false;
    }

    if (total_count == 0) {
        max_distance = 0;
        return true;
    }

    if (counts[0] == total_count) {
        max_distance = kWaypointCount * total_count;
        return true;
    }

    std::uint64_t min_nonzero_idx = 0;
    for (std::size_t idx = 1; idx < kWaypointCount; ++idx) {
        if (counts[idx] > 0) {
            min_nonzero_idx = static_cast<std::uint64_t>(idx);
            break;
        }
    }

    max_distance = min_nonzero_idx + kWaypointCount * (total_count - 1);
    return true;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << (argc > 0 ? argv[0] : "max_waypoint_distance") << " <input_file>\n";
        return 1;
    }

    std::uint64_t max_distance = 0;
    const std::string_view input_arg(argv[1]);

    if (input_arg == "-") {
        if (!compute_max_distance(std::cin, max_distance)) {
            return 1;
        }
    } else {
        std::ifstream file(argv[1], std::ios::binary);
        if (!file) {
            std::cerr << "Error: could not open file '" << argv[1] << "'\n";
            return 1;
        }
        if (!compute_max_distance(file, max_distance)) {
            return 1;
        }
    }

    std::cout << "Maximum distance covered: " << max_distance << '\n';
    return 0;
}
