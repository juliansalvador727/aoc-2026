#include <iostream>
#include <set>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>  
#include <format>  

int main() {
    std::string line;
    std::getline(std::cin, line);

    std::istringstream input(line);
    std::vector<std::string> items;

    std::string token;

    while (input >> token) {
        items.push_back(token.substr(1, token.size()-2));
    }

    std::vector<std::vector<std::string>> permutations;
    auto values = items;

    for (int copy = 1; copy < 3; ++copy) {
        values.insert(values.end(), items.begin(), items.end());
    }
    std::sort(values.begin(), values.end());

    // all permutations of size 1, 2, ... , n  1 <= n <= values.size()
    for (int k = 1; k <= 3 && k <= values.size(); ++k) {
        auto middle = values.begin() + k;
        do {
            permutations.emplace_back(values.begin(), middle);
            std::reverse(middle, values.end());
        } while (std::next_permutation(values.begin(),values.end()));
    }
    int ans = 0;

    std::set<int> seen{0};

    for (const auto& button_press_combo : permutations) {
        std::string cur = "0";

        for (const auto& cmd : button_press_combo) {
            if (cmd[0] == '*') {
                long long cur_int = std::stoi(cur);
                long long multiplier = std::stoi(cmd.substr(1));
                cur_int *= multiplier;
                cur = std::to_string(cur_int);

            } else if (cmd[0] == '/') {
                long long cur_int = std::stoi(cur);
                long long divider = std::stoi(cmd.substr(1));
                cur_int /= divider;
                cur = std::to_string(cur_int);

            } else if (cmd == "oct") {
                long long cur_int = std::stoi(cur);
                std::stringstream ss;
                ss << std::oct << cur_int;
                std::string octal_str = ss.str();
                cur = octal_str;

            } else if (cmd == "bksp") {
                long long cur_int = std::stoi(cur);
                cur_int /= 10;
                cur = std::to_string(cur_int);

            } else if (cmd.find("->") == std::string::npos) {
                if (cur == "0") cur = cmd;
                else cur.append(cmd);

            } else {
                auto arrow = cmd.find("->");
                std::string from = cmd.substr(0, arrow);
                std::string to = cmd.substr(arrow + 2);

                std::size_t pos = 0;
                while ((pos = cur.find(from, pos)) != std::string::npos) {
                    cur.replace(pos, from.size(), to);
                    pos += to.size();
                }
            }
            cur = std::to_string(std::stoi(cur));
        }
        long long result = std::stoi(cur);
        if (seen.insert(result).second) {
            ans += result;
        }
    }
    std::cout << ans << std::endl;

}