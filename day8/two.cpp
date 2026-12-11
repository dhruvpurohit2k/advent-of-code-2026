#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <print>
#include <vector>

char get_char_at(std::string seed, uint64_t idx)
{
    uint64_t l0 = seed.size();
    while (idx >= l0) {
        auto diff = idx - l0;
        auto N = static_cast<uint64_t>(
                     std::floor((-1.0 + std::sqrt(1.0 + 8.0 * static_cast<double>(diff))) / 2))
            + 1;
        while (l0 + (N - 1) * N / 2 > idx)
            --N;
        while (l0 + N * (N + 1) / 2 <= idx)
            ++N;
        auto ln = l0 + N * (N + 1) / 2;

        idx = (N - 1) + (ln - 1 - idx);
    }

    return seed[idx];
}

std::string solve(std::string seed, uint64_t start, int length)
{
    std::string result;
    result.reserve(length);
    for (uint64_t offset = 0; offset < length; ++offset) {
        result.push_back(get_char_at(seed, (start - 1) + offset));
    }

    return result;
}

int main(int argc, char* argv[])
{
    std::string file_name;
    if (argc < 2) {
        file_name = "input";
    } else {
        file_name = std::string(argv[1]);
    }
    std::ifstream file(file_name);
    if (!file.is_open()) {
        std::cerr << "Error opening file";
        return 1;
    }
    std::string line;
    std::vector<std::string> content;
    content.reserve(3);

    while (std::getline(file, line)) {
        content.push_back(line);
    }

    std::string s;

    uint64_t start = -1;
    int length = -1;

    for (const auto& c : content) {
        auto colon = c.find(':');

        auto key = c.substr(0, colon);
        auto value = c.substr(colon + 2);

        if (key == "Seed") {
            s = value;
        } else if (key == "Password start") {
            start = std::stoll(value, 0);
        } else {
            length = std::stoi(value, 0);
        }
    }

    std::print("{}\n", solve(s, start + 100'000'000'000'000ULL, length));
    return 0;
}
