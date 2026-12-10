#include <algorithm>
#include <charconv>
#include <cmath>
#include <fstream>
#include <limits>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

std::unordered_set<int> set;

void build_adj_mat(
    std::vector<std::vector<int>>& adj_mat,
    const std::vector<std::string>& lines)
{
    for (std::string_view line : lines) {
        if (line.empty())
            continue;

        auto connection = std::views::split(line, '-');
        auto it = connection.begin();

        // Parse start node
        std::string_view start_sv((*it).begin(), (*it).end());
        int start = 0;

        std::from_chars(
            start_sv.data(),
            start_sv.data() + start_sv.size(),
            start);

        // Parse comma-separated destination nodes
        ++it;
        std::string_view dest_list((*it).begin(), (*it).end());

        for (auto dest_range : std::views::split(dest_list, ',')) {
            std::string_view dest_sv(
                dest_range.begin(), dest_range.end());

            int destination = 0;

            std::from_chars(
                dest_sv.data(),
                dest_sv.data() + dest_sv.size(),
                destination);

            adj_mat[start][destination] = 1;
            adj_mat[destination][start] = 1;
        }
    }
}

int get_max_number(const std::vector<std::string>& lights)
{
    int max = std::numeric_limits<int>::min();

    for (const auto& line : lights) {
        for (const auto split1 : std::views::split(line, '-')) {
            if (split1.empty())
                continue;

            for (const auto split2 : std::views::split(split1, ',')) {
                if (split2.empty())
                    continue;

                std::string_view sv(split2.begin(), split2.end());

                int number = 0;

                std::from_chars(
                    sv.data(),
                    sv.data() + sv.size(),
                    number);

                set.insert(number);
                max = std::max(max, number);
            }
        }
    }

    return max;
}

int get_distance_btw(
    const std::vector<std::vector<int>>& adj_mat,
    int i, int max, int target)
{
    std::unordered_set<int> visited;
    std::queue<int> q;

    q.push(i);
    visited.insert(i);

    int level = -1;

    while (!q.empty()) {
        int s = q.size();
        ++level;

        for (int j = 0; j < s; ++j) {
            int t = q.front();
            q.pop();

            if (t == target)
                return level;

            for (int j = 0; j < max; ++j) {
                if (adj_mat[t][j] == 0)
                    continue;

                if (visited.count(j) < 1) {
                    q.push(j);
                    visited.insert(j);
                }
            }
        }
    }

    return -1;
}

std::vector<int> get_corners(
    const std::vector<std::vector<int>>& adj_mat,
    int max)
{
    std::vector<int> corners;
    corners.reserve(4);

    for (int i = 0; i < max; ++i) {
        int count = 0;

        for (int j = 0; j < max; ++j) {
            if (adj_mat[i][j] == 1)
                ++count;
        }

        if (count == 2)
            corners.push_back(i);
    }

    return corners;
}

std::pair<int, int> coords(
    const std::vector<std::vector<int>>& adj_mat,
    int corner_1, int corner_2,
    int target, int edge, int max)
{
    int da = get_distance_btw(adj_mat, corner_1, max, target);
    int db = get_distance_btw(adj_mat, corner_2, max, target);

    int x = (da - db + edge - 1) >> 1;
    int y = da - x;

    return { x, y };
}

int main(int argc, char* argv[])
{
    std::string file_name;

    if (argc < 2) {
        file_name = "input";
    } else {
        file_name = argv[1];
    }

    std::ifstream file(file_name);

    if (!file.is_open()) {
        std::println("Unable to open input file");
        return 1;
    }

    std::string line;
    std::vector<std::string> lights;

    while (std::getline(file, line)) {
        if (!line.empty())
            lights.emplace_back(line);
    }

    if (lights.empty()) {
        std::println("Input file is empty");
        return 1;
    }

    int max = get_max_number(lights) + 1;
    int edge = static_cast<int>(std::sqrt(set.size()));

    std::vector<std::vector<int>> adj_mat(
        max, std::vector<int>(max, 0));

    build_adj_mat(adj_mat, lights);

    auto corners = get_corners(adj_mat, max);

    if (corners.size() != 4) {
        std::println("Invalid number of corners");
        return 1;
    }

    const std::pair<int, int> one = { 47, 30 };
    const std::pair<int, int> two = { 29, 59 };
    const std::pair<int, int> three = { 56, 35 };

    // Select the first corner
    int a = corners[0];
    int b = -1;

    // Find an adjacent corner
    for (int j = 1; j < corners.size(); ++j) {
        if (get_distance_btw(
                adj_mat, a, max, corners[j])
            == edge - 1) {
            b = corners[j];
            break;
        }
    }

    if (b == -1) {
        std::println("Adjacent corner not found");
        return 1;
    }

    // Calculate temporary coordinates
    const auto one_coords = coords(adj_mat, a, b, 1, edge, max);

    const auto two_coords = coords(adj_mat, a, b, 2, edge, max);

    const auto three_coords = coords(adj_mat, a, b, 3, edge, max);

    const auto tts_coords = coords(adj_mat, a, b, 2026, edge, max);

    // Try all eight possible orientations
    for (auto swap : { false, true }) {
        for (auto sx : { 1, -1 }) {
            for (auto sy : { 1, -1 }) {

                // Rotate or reflect the coordinates
                const auto transform =
                    [swap, sx, sy](std::pair<int, int> p) {
                        auto [x, y] = p;

                        if (swap)
                            std::swap(x, y);

                        return std::pair { sx * x, sy * y };
                    };

                // Transform light 1
                auto [x1, y1] = transform(one_coords);

                // Calculate translation offset
                int dx = one.first - x1;
                int dy = one.second - y1;

                // Apply orientation and translation
                const auto translate =
                    [&](std::pair<int, int> p) {
                        auto [x, y] = transform(p);

                        return std::pair { x + dx, y + dy };
                    };

                // Validate light 2
                if (translate(two_coords) != two)
                    continue;

                // Validate light 3
                if (translate(three_coords) != three)
                    continue;

                // Correct orientation found
                auto [x, y] = translate(tts_coords);

                std::println("{},{}", x, y);

                return 0;
            }
        }
    }

    std::println("No valid orientation found");

    return 1;
}
