#include <fstream>
#include <iostream>
#include <print>
#include <string>

int get_min_count(std::string& line)
{
    for (int l = 1; l < line.length(); ++l) {
        std::string min_str = line.substr(0, l);
        int i = 0, j = i;
        bool is_valid = true;
        while (j < line.length()) {

            if (line[j] != '?' && min_str[i] != line[j] && min_str[i] == '?') {
                min_str[i] = line[j];
            } else if (line[j] != '?' && min_str[i] != line[j] && min_str[i] != '?') {
                is_valid = false;
                break;
            }
            i = (i + 1) % min_str.length();
            ++j;
        }
        if (is_valid)
            return l;
    }
    return line.length();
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
    std::string line;
    std::string concat_line;
    int count = 0;
    while (getline(file, line)) {
        concat_line += line;
    }
    std::print("{}\n", get_min_count(concat_line));

    return 0;
}
