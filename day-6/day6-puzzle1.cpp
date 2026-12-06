#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <queue>

int main() {
    std::unordered_map<int, std::vector<int>> adj;
    std::string line;

    while(std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) break;

        std::size_t dash = line.find('-');
        int id = std::stoi(line.substr(0, dash));

        std::stringstream ss(line.substr(dash + 1));
        std::string token;
        while (std::getline(ss, token, ',')) {
            int other = std::stoi(token);
            adj[id].push_back(other);
            adj[other].push_back(id);
        }
    }
    int n = adj.size();
    std::vector<int> corners;
    for (const auto& [light, nei] : adj) {
        if (nei.size() == 2) {
            corners.push_back(light);
        }
    }
    std::queue<std::pair<int,int>> q{};
    std::unordered_map<int, int> mask;
    for (int i = 0; i < corners.size(); ++i) {
        mask[corners[i]] |= 1 << i;
        q.push({corners[i], i});
    }

    int ans = 0;
    bool end = false;
    while (!q.empty()) {
        auto [light, mask_id] = q.front();
        q.pop();
        for (const auto& nei : adj[light]) {
            if (!((mask[nei] >> mask_id) & 1)) {
                mask[nei] |= 1 << mask_id;
                if (mask[nei] == 0b1111) {
                    ans = nei;
                    std::cout << ans << std::endl;
                    return 0;
                }
                q.push({nei, mask_id});
            }
        }
    }
    return 0;
}