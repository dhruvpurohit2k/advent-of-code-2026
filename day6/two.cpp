#include <algorithm>
#include <fstream>
#include <limits>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

void build_adj_mat(std::vector<std::vector<int>>& adj_mat, const std::vector<std::string>& lines)
{
    for (std::string_view line : lines) {
        auto connection = std::views::split(line, '-');
        auto it = connection.begin();

        // Parse start node
        std::string_view start_sv((*it).begin(), (*it).end());
        int start = 0;
        std::from_chars(start_sv.data(), start_sv.data() + start_sv.size(), start);

        // Parse comma-separated destination nodes
        ++it;
        std::string_view dest_list((*it).begin(), (*it).end());
        for (auto dest_range : std::views::split(dest_list, ',')) {
            std::string_view dest_sv(dest_range.begin(), dest_range.end());
            int destination = 0;
            std::from_chars(dest_sv.data(), dest_sv.data() + dest_sv.size(), destination);

            adj_mat[start][destination] = 1;
            adj_mat[destination][start] = 1;
        }
    }
}

int get_max_number(const std::vector<std::string>& lights)
{
    int max = std::numeric_limits<int>::min();
    for (auto line : lights) {
        for (const auto split1 : std::views::split(line, '-')) {
            if (split1.empty())
                continue;
            for (const auto split2 : std::views::split(split1, ',')) {
                if (split2.empty())
                    continue;
                max = std::max(max, std::stoi(std::string_view(split2).data(), 0));
            }
        }
    }

    return max;
}

int get_distance_btw(const std::vector<std::vector<int>>& adj_mat, int i, int max, int target)
{
    std::unordered_set<int> visited;
    std::queue<int> q;
    q.push(i);
    visited.insert(i);
    int max_count = 0;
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
        if (q.size() != 0) {
            max_count = q.size();
        }
    }
    return -1;
}

std::vector<int> get_corners(std::vector<std::vector<int>> adj_mat, int max)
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
int main(int argc, char* argv[])
{
    std::string file_name;
    if (argc < 2) {
        file_name = "input";
    } else {
        file_name = std::move(std::string(argv[1]));
    }
    std::ifstream file(file_name);

    std::string line;
    std::vector<std::string> lights;
    while (std::getline(file, line)) {
        lights.emplace_back(line);
    }

    int max = get_max_number(lights) + 1;

    std::vector<std::vector<int>> adj_mat(max, std::vector<int>(max, 0));
    build_adj_mat(adj_mat, lights);

    auto corners = get_corners(adj_mat, max);
    return 0;
}
