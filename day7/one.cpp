#include <fstream>
#include <iostream>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::unordered_map<std::string, std::pair<int, int>> map;
std::unordered_map<std::string, std::string> instruction_map;

enum InstructionType {
    NORMAL_COORDINATE_INSTRUCTION,
    RELATIVE_INSTRUCTION,
    BETWEEN_INSTRUCTION,
};

std::vector<std::string> get_words(const std::string& instruction)
{
    std::vector<std::string> words;
    words.reserve(5);
    for (auto w : std::views::split(instruction, ' ')) {
        if (w.empty())
            continue;
        words.emplace_back(w.begin(), w.end());
    }

    return words;
}
std::pair<int, int> parse_cordinate(const std::string& str)
{
    std::vector<int> nums;
    nums.reserve(2);
    for (auto c : std::views::split(str, ',')) {
        nums.push_back(std::stoi(std::string(c.begin(), c.end())));
    }
    return { nums[0], nums[1] };
}

InstructionType get_instruction_type(const std::string& instruction)
{
    if (instruction.contains(" is at ")) {
        return NORMAL_COORDINATE_INSTRUCTION;
    } else if (instruction.contains(" from ")) {
        return RELATIVE_INSTRUCTION;
    }
    return BETWEEN_INSTRUCTION;
}

std::pair<int, int> resolve(std::string name)
{
    if (map.contains(name)) {
        return map.at(name);
    }

    const auto& instruction = instruction_map.at(name);

    auto words = get_words(instruction);

    switch (get_instruction_type(instruction)) {
    case NORMAL_COORDINATE_INSTRUCTION: {
        map[name] = parse_cordinate(words[3]);
        break;
    }
    case RELATIVE_INSTRUCTION: {
        auto [dx, dy] = parse_cordinate(words[2]);
        auto [x, y] = resolve(words[4]);
        map[name] = { x + dx, y + dy };
        break;
    }
    case BETWEEN_INSTRUCTION: {
        auto [x1, y1] = resolve(words[3]);
        auto [x2, y2] = resolve(words[5]);
        map[name] = {
            (x1 + x2) >> 1,
            (y1 + y2) >> 1
        };
        break;
    }
    }

    return map[name];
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
        std::cerr << "Error opening the file " << file_name << std::endl;
        return 1;
    }

    std::string line;

    while (std::getline(file, line)) {
        auto words = get_words(line);
        if (words.size() == 0)
            continue;
        instruction_map[words[0]] = line;
    }
    auto [x, y] = resolve("SHOVEL");
    std::print("{} {}\n", x, y);
    return 0;
}
