#include <fstream>
#include <iostream>
#include <print>
#include <vector>

int main(int argc, char* argv[])
{
    std::string file_name;
    if (argc < 2) {
        file_name = "input";
    } else {
        file_name = std::move(std::string(argv[1]));
    }
    std::ifstream file(file_name);

    if (!file.is_open()) {
        std::cerr << "Error while opening the file" << std::endl;
        return 1;
    }

    std::vector<std::vector<char>> grid;
    std::string line;
    int cols = -1;
    while (std::getline(file, line)) {
        if (cols == -1) {
            cols = line.size();
        }
        grid.push_back(std::vector<char>(cols, 0));
        for (int i = 0; i < line.size(); ++i) {
            if (line[i] == '#') {
                grid.back()[i] = 1;
            }
        }
    }

    int count = 0;

    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) {
            if (grid[i][j] == 0)
                continue;

            for (int k = 1; i + k < grid.size() && j + k < grid[0].size(); ++k) {
                if (
                    grid[i + k][j] == 1
                    && grid[i][j + k] == 1
                    && grid[i + k][j + k] == 1)
                    ++count;
            }
        }
    }
    std::print("count = {}\n", count);
    std::print("rows = {}, cols = {}\n", grid.size(), grid[0].size());

    return 0;
}
