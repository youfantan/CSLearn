#include <iostream>
#include <fstream>
#include <random>
#include <vector>

constexpr uint32_t REPEAT_TIMES = 30;

bool execute_once(std::string_view word, std::mt19937& random);

int main(int argc, char** argv) {
    std::cout << "Demo - Puzzles - Comprehensive Investigation to C/C++" << std::endl;
    std::ifstream input_file("puzzles.txt", std::ios::in);
    std::vector<std::string> puzzles;
    while (!input_file.eof()) {
        char buffer[1024];
        input_file.getline(buffer, 1024);
        puzzles.emplace_back(buffer);
    }
    std::random_device rd;
    std::mt19937 random(rd());
    std::uniform_int_distribution<uint32_t> distribution(0, puzzles.size() - 1);
    uint32_t score = 0;

    if (argc == 2 && std::string(argv[1]) == "advanced") {
        for (int i = 0; i < REPEAT_TIMES; ++i) {
            std::cout << "Advanced Mode" << std::endl;
            auto r = distribution(random);
            const auto& word = puzzles[r];
            if (execute_once(word, random)) {
                std::cout << "\033[32mright\033[37m" << std::endl;
                ++score;
            } else {
                std::cout << "\033[31mwrong\033[37m" << std::endl;
                std::cout << "\033[31m" << word << "\033[37m" << std::endl;
            }
            if (score == 10) {
                std::cout << "You win!" << std::endl;
                std::cout << "Times: " << i + 1 << std::endl;
                return 0;
            }
        }
        std::cout << "You loss." << std::endl;
        std::cout << "Score: " << score << std::endl;
        return 0;
    }

    auto r = distribution(random);
    const auto& word = puzzles[r];
    if (execute_once(word, random)) {
        std::cout << "\033[32mright\033[37m" << std::endl;
        ++score;
    } else {
        std::cout << "\033[31mwrong\033[37m" << std::endl;
        std::cout << "\033[31m" << word << "\033[37m" << std::endl;
    }
    return 0;
}

bool execute_once(std::string_view word, std::mt19937& random) {
    std::uniform_int_distribution<uint32_t> distribution(0, word.length() - 1);
    uint32_t first_underline = distribution(random);
    uint32_t second_underline = distribution(random);
    std::string generated(word);
    generated[first_underline] = '_';
    generated[second_underline] = '_';
    std::cout << generated << std::endl;
    std::string input;
    std::getline(std::cin, input);
    if (input != word) {
        return false;
    }
    return true;
}