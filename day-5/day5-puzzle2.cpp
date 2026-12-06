#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <format>
#include <set>
#include <queue>

int main() {
    std::string line;
    std::getline(std::cin, line);

    std::istringstream input(line);
    std::vector<std::string> items;
    std::string token;

    while (input >> token) {
        items.push_back(token.substr(1, token.size() - 2));
    }

    std::set<int> seen{0};
    std::queue<int> pending;
    pending.push(0);

    long long ans = 0;

    while (!pending.empty()) {
        int value = pending.front();
        pending.pop();

        for (const auto& cmd : items) {
            std::string cur = std::to_string(value);

            if (cmd[0] == '*') {
                long long multiplier = std::stoll(cmd.substr(1));

                // Check before multiplying to avoid overflow.
                if (value != 0 && multiplier > 9999 / value)
                    continue;

                cur = std::to_string(value * multiplier);

            } else if (cmd[0] == '/') {
                long long divider = std::stoll(cmd.substr(1));
                cur = std::to_string(value / divider);

            } else if (cmd == "oct") {
                long long cur_int = std::stoi(cur);
                std::stringstream ss;
                ss << std::oct << cur_int;
                std::string octal_str = ss.str();
                cur = octal_str;


            } else if (cmd == "bksp") {
                cur = std::to_string(value / 10);

            } else if (cmd.find("->") == std::string::npos) {
                if (value == 0) cur = cmd;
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
            auto first = cur.find_first_not_of('0');
            cur = first == std::string::npos ? "0" : cur.substr(first);
            if (cur.size() > 4)
                continue;

            int next = std::stoi(cur);

            if (seen.insert(next).second) {
                ans += next;
                pending.push(next);
            }
        }
    }

    std::cout << ans << '\n';
}