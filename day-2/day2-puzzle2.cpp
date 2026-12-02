#include <iostream>
#include <string>
#include <unordered_map>

int problem_one(std::string tape) {

    std::unordered_map<char,int> table;
    std::string pattern = "roygbv";
    int i = 0;
    for (const auto& c : pattern) {
        table[c] = i;
        i++;
    }
    int distance = 0;

    char current = pattern[distance % 6];

    // note that current = distance % 6;
    for (const auto& c : tape) {
        char current = pattern[distance % 6];
        int add_distance = table[c] - table[current];
        if (add_distance > 0) {
            distance += add_distance;
        } else if (add_distance == 0) {
            distance += 6;
        } else if (add_distance < 0) {
            distance += 6 + add_distance;
        }
    }
    return distance;
}

int main() {
    // use a greedy approach here, we also want to choose / take
    // the option that gives us the highest distance at the current moment
    // so since we start at red, we want to use red
    // then take v
    // then take g
    // then take y
    // then take o

    std::string input_tape;
    std::cin >> input_tape;

    std::unordered_map<char,int> count;
    for (const auto& c : input_tape) {
        count[c] += 1;
    }
    std::string greedy_tape = "";
    for (char c : std::string("rvbgyo")) {
        greedy_tape.append(count[c], c);
    }
    int distance = problem_one(greedy_tape);
    std::cout << distance << std::endl;
}