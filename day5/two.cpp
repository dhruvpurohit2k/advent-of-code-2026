#include <chrono>
#include <fstream>
#include <iostream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

std::unordered_set<int> set;
int sum = 0;
std::vector<int> sums;
std::string apply_operation(std::string current, std::string operation)
{
    std::string inner = operation.substr(1, operation.size() - 2);
    if (inner.size() == 1) {
        return current + inner;
    } else if (inner[0] == '*') {
        return std::to_string(std::stoi(current) * (inner[1] - '0'));
    } else if (inner[0] == '/') {
        return std::to_string(std::stoi(current) / (inner[1] - '0'));
    } else if (inner == "bksp") {
        if (current.size() == 1)
            return "0";
        return current.substr(0, current.size() - 1);
    } else if (inner.contains("->")) {
        std::replace(current.begin(), current.end(), inner[0], inner[3]);
        return current;
    } else {
        return std::format("{:o}", std::stoi(current));
    }
}

void get_sum_combinations(std::vector<std::string> operations, int c, std::string current)
{
    if (current.size() > 4)
        return;
    int n = std::stoi(current);
    if (set.count(n) < 1) {
        set.insert(n);
        sums.push_back(n);
        sum += sums.back();
    } else {
        return;
    }
    int i = 0;
    for (int i = 0; i < operations.size(); ++i) {
        get_sum_combinations(operations, c + 1, apply_operation(current, operations[i]));
    }
}

int main(int argc, char* argv[])
{

    std::string file_name;

    if (argc > 1) {
        file_name = std::string(argv[1]);
    } else {
        file_name = "input";
    }

    std::ifstream file(file_name);

    if (!file.is_open()) {
        std::cerr << std::format("Error opening the file {}\n", file_name);
        return 1;
    }

    std::string operators_line;
    std::getline(file, operators_line);
    std::string_view operators_line_view(operators_line);

    std::vector<std::string> operations;

    for (const auto word : std::views::split(operators_line_view, ' ')) {
        if (!word.empty()) {
            operations.emplace_back(word.begin(), word.end());
        }
    }
    std::string current = "0";
    get_sum_combinations(operations, 0, current);
    std::sort(sums.begin(), sums.end());
    for (int n : sums) {
        std::print("{}\n", n);
    }
    std::print("sum - {}\n", sum);

    return 0;
}
