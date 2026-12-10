#include <algorithm>
#include <cmath>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::unordered_map<std::string, int> ids;
std::vector<std::vector<std::string>> instructions;

int get_id(const std::string& name)
{
    if (!ids.contains(name)) {
        int id = ids.size();
        ids[name] = id;
    }

    return ids.at(name);
}

std::vector<std::string> get_words(const std::string& instruction)
{
    std::vector<std::string> words;

    for (auto w : std::views::split(instruction, ' ')) {
        if (!w.empty())
            words.emplace_back(w.begin(), w.end());
    }

    return words;
}

std::pair<int, int> parse_coordinate(const std::string& str)
{
    auto pos = str.find(',');

    return {
        std::stoi(str.substr(0, pos)),
        std::stoi(str.substr(pos + 1))
    };
}

int main(int argc, char* argv[])
{
    std::string file_name = argc < 2 ? "input" : argv[1];

    std::ifstream file(file_name);

    if (!file.is_open()) {
        std::println("Error opening {}", file_name);
        return 1;
    }

    std::string line;

    // Step 1: Assign every location a unique column.
    while (std::getline(file, line)) {
        auto words = get_words(line);

        if (words.empty())
            continue;

        get_id(words[0]);

        if (words[2] == "between") {
            get_id(words[3]);
            get_id(words[5]);
        } else if (words[2] != "at") {
            get_id(words[4]);
        }

        instructions.push_back(std::move(words));
    }

    int n = ids.size();
    int m = instructions.size();

    // Last two columns contain the x and y constants.
    std::vector<std::vector<long double>> matrix(
        m, std::vector<long double>(n + 2, 0));

    // Step 2: Convert instructions into linear equations.
    for (int i = 0; i < m; ++i) {
        const auto& words = instructions[i];

        int a = ids.at(words[0]);

        if (words[2] == "at") {
            auto [x, y] = parse_coordinate(words[3]);

            matrix[i][a] = 1;
            matrix[i][n] = x;
            matrix[i][n + 1] = y;
        } else if (words[2] == "between") {
            int b = ids.at(words[3]);
            int c = ids.at(words[5]);

            matrix[i][a] += 2;
            matrix[i][b] -= 1;
            matrix[i][c] -= 1;
        } else {
            int b = ids.at(words[4]);
            auto [dx, dy] = parse_coordinate(words[2]);

            matrix[i][a] += 1;
            matrix[i][b] -= 1;

            matrix[i][n] = dx;
            matrix[i][n + 1] = dy;
        }
    }

    // Step 3: Gauss-Jordan elimination.
    constexpr long double EPS = 1e-10L;

    std::vector<int> pivot_row(n, -1);

    int row = 0;

    for (int col = 0; col < n && row < m; ++col) {
        int pivot = row;

        // Find the best pivot.
        for (int i = row + 1; i < m; ++i) {
            if (std::abs(matrix[i][col]) > std::abs(matrix[pivot][col])) {
                pivot = i;
            }
        }

        // This variable has no available pivot.
        if (std::abs(matrix[pivot][col]) < EPS)
            continue;

        std::swap(matrix[row], matrix[pivot]);

        // Normalize the pivot to 1.
        long double divisor = matrix[row][col];

        for (int j = col; j < n + 2; ++j)
            matrix[row][j] /= divisor;

        // Eliminate this variable from every other row.
        for (int i = 0; i < m; ++i) {
            if (i == row)
                continue;

            long double factor = matrix[i][col];

            if (std::abs(factor) < EPS)
                continue;

            for (int j = col; j < n + 2; ++j) {
                matrix[i][j] -= factor * matrix[row][j];
            }
        }

        pivot_row[col] = row;
        ++row;
    }

    // Step 4: Extract a uniquely determined location.
    auto print_location = [&](const std::string& name) {
        if (!ids.contains(name)) {
            std::println("{} not found", name);
            return;
        }

        int col = ids.at(name);
        int r = pivot_row[col];

        if (r == -1) {
            std::println("{} cannot be determined", name);
            return;
        }

        // Check whether this location depends on
        // any other unresolved variables.
        for (int j = 0; j < n; ++j) {
            if (j != col && std::abs(matrix[r][j]) > EPS) {
                std::println("{} cannot be uniquely determined", name);
                return;
            }
        }

        auto x = std::llround(matrix[r][n]);
        auto y = std::llround(matrix[r][n + 1]);

        std::println("{}: {},{}", name, x, y);
    };

    print_location("SHOVEL");
    print_location("X");

    return 0;
}
