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
int main()
{

    std::ifstream file("./input");
    if (!file.is_open()) {
        std::cerr << "Error opening the input file" << std::endl;
        return 1;
    }
    std::string content;
    std::getline(file, content);
    int pos = 0;
    int distance = 0;
    for (int i = 0; i < content.size(); ++i) {
        distance += (mapping(content[i]) - pos) <= 0 ? mapping(content[i]) - pos + length : mapping(content[i]) - pos;
        pos = mapping(content[i]);
    }
    std::cout << distance << std::endl;
    return 0;
}
