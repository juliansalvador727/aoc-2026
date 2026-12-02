// roygbv
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    // we need to keep track of the current state (with respect to red, i.e. 6)
    // and then calculate the distance to our next state (with respect to red, i.e. 6)
    // if cur = r, next = o, then offset[o] = 1
    // y 2
    // g 3
    // b 4
    // v 5
    // r 6 etc...
    // what if cur = y? then if next o,

    std::unordered_map<char,int> table;
    std::string pattern = "roygbv";
    int i = 0;
    for (const auto& c : pattern) {
        table[c] = i;
        i++;
    }
    std::string tape = "";
    std::cin >> tape;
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

    std::cout << distance << std::endl;
    return 0;

}