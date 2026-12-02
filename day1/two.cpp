#include <fstream>
#include <iostream>
int main()
{
    std::ifstream file("./input_1");
    if (!file.is_open()) {
        std::cerr << "Error opening the file";
        return 1;
    }
    std::string line;
    int freq[900] { };
    while (std::getline(file, line)) {
        int number = std::stoi(line, 0, 10);
        ++freq[number - 100];
    }
    int one = -1;
    int two = -1;
    int three = -1;
    for (int i = 0; i < 900; ++i) {
        if (freq[i] == 0)
            continue;
        if (one == -1 || freq[i] < freq[one]) {
            three = two;
            two = one;
            one = i;
        } else if (two == -1 || freq[i] < freq[two]) {
            three = two;
            two = i;
        } else if (three == -1 || freq[i] < freq[three]) {
            three = i;
        }
    }
    std::cout << (one + 100) * (two + 100) * (three + 100);

    return 0;
}
