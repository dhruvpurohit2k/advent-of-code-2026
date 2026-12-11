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

    long long start = -1;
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
    // std::print("{} {} {}\n",s,start,length);
    int n = 0;
    start += 100000000000000;
    s.reserve(s.length() + start + length);
    while (s.length() < start + length) {
        for (int i = n + n; i >= n; --i) {
            s += s[i];
        }
        ++n;
    }
    // std::print("{}\n", s);
    std::print("{}\n", s.substr(start - 1, length));

    return 0;
}
