#include <fstream>
#include <iostream>
#include <unordered_map>

constexpr int mapping(char c)
{
    switch (c) {
    case 'r':
        return 0;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;

    default:
        return -1;
    }
}
constexpr int length = 6;
int main(int argc, char* argv[])
{
    std::string file_name;
    if (argc < 2) {
        file_name = "./input";
    } else {
        file_name = std::string(argv[1]);
    }
    std::ifstream file(file_name);
    if (!file.is_open()) {
        std::cerr << "Error opening the input file" << std::endl;
        return 1;
    }
    std::string content;
    std::getline(file, content);
    int freq[6] { };
    for (int i = 0; i < content.size(); ++i) {
        ++freq[mapping(content[i])];
    }
    int pos = 0;
    int distance = freq[0] * length;
    for (int i = 5; i > 0; --i) {
        if (freq[i] == 0)
            continue;
        distance += (i - pos) < 0 ? i - pos + length : i - pos;
        distance += (freq[i] - 1) * length;
        pos = i;
    }
    std::cout << distance << std::endl;
    return 0;
}
