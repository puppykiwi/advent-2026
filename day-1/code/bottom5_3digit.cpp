#include <algorithm>
#include <charconv>
#include <cctype>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <istream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

bool is_three_digit(int value) {
    return (value >= 100 && value <= 999) || (value >= -999 && value <= -100);
}

void count_from_stream(std::istream& in, std::unordered_map<int, std::size_t>& counts) {
    std::string line;
    while (std::getline(in, line)) {
        std::string token = trim(line);
        if (token.empty()) {
            continue;
        }

        int value = 0;
        const char* begin = token.data();
        const char* end = begin + token.size();
        auto [ptr, ec] = std::from_chars(begin, end, value);
        if (ec == std::errc{} && ptr == end && is_three_digit(value)) {
            ++counts[value];
        }
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    std::unordered_map<int, std::size_t> counts;

    if (argc > 1 && std::string(argv[1]) != "-") {
        std::ifstream file(argv[1]);
        if (!file) {
            std::cerr << "Error: could not open file '" << argv[1] << "'\n";
            return 1;
        }
        count_from_stream(file, counts);
    } else {
        count_from_stream(std::cin, counts);
    }

    std::vector<std::pair<int, std::size_t>> items(counts.begin(), counts.end());
    const std::size_t bottom_n = std::min<std::size_t>(5, items.size());

    std::partial_sort(
        items.begin(),
        items.begin() + static_cast<std::ptrdiff_t>(bottom_n),
        items.end(),
        [](const auto& a, const auto& b) {
            if (a.second != b.second) {
                return a.second < b.second;
            }
            return a.first < b.first;
        });

    for (std::size_t i = 0; i < bottom_n; ++i) {
        std::cout << items[i].first << " (" << items[i].second << ")\n";
    }

    return 0;
}
