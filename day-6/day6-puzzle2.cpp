#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include <sstream>
#include <queue>
#include <array>    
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
    int side_length = 1;
    while (side_length * side_length < n) {
        side_length++;
    }
    std::vector<int> corners;
    for (const auto& [light, nei] : adj) {
        if (nei.size() == 2) {
            corners.push_back(light);
        }
    }
    std::queue<std::pair<int,int>> q{};
    std::unordered_map<int, int> mask;
    std::unordered_map<int, std::array<int, 4>> dist;
    for (int i = 0; i < corners.size(); ++i) {
        mask[corners[i]] |= 1 << i;
        dist[corners[i]][i] = 0;  
        q.push({corners[i], i});
    }

    int ans = -1;
    while (!q.empty()) {
        auto [light, mask_id] = q.front();
        q.pop();
        for (const auto& nei : adj[light]) {
            if (!((mask[nei] >> mask_id) & 1)) {
                mask[nei] |= 1 << mask_id;
                dist[nei][mask_id] = dist[light][mask_id] + 1;
                if (mask[nei] == 0b1111 && ans == -1) {
                    ans = nei;
                }
                q.push({nei, mask_id});
            }
        }
    }

    // add distance tracking to part 1
    // now part 2

    int next_corner = 1;
    while (dist[corners[next_corner]][0] != side_length - 1){
        next_corner++;
    }
    std::unordered_map<int, std::pair<int, int>> pos;
    for (const auto& [light, d] : dist) {
        int c = (d[0] - d[next_corner] + (side_length-1)) / 2;
        int r = d[0] - c;
        pos[light] = {r, c};
    }

    // 8 orientations
    auto orient = [](int k, int a, int b) -> std::pair<int,int> {
        if (k >= 4) {
            std::swap(a,b);
        }
        for (int i = 0; i < k % 4; ++i) {
            int t = a;
            a = -b;
            b = t;
        }

        return {a, b};
    };

    int p1x = 47, p1y = 30, p2x = 29, p2y = 59, p3x = 56, p3y = 35;
    for (int k = 0; k < 8; ++k) {
        auto[a2, b2] = orient(k, pos[2].first-pos[1].first, pos[2].second-pos[1].second);
        auto[a3, b3] = orient(k, pos[3].first - pos[1].first, pos[3].second-pos[1].second);

        int spacing = (p2y - p1y) / b2;
        if (a2 != 0) {
            spacing = (p2x - p1x) / a2;
        }
        if (spacing <= 0) {
            continue;
        }

        if (a2 * spacing != p2x - p1x || b2 * spacing != p2y - p1y || a3 * spacing != p3x - p1x || b3 * spacing != p3y - p1y) {
            continue;
        }
        auto[a, b] = orient(k, pos[2026].first - pos[1].first, pos[2026].second - pos[1].second);
        std::cout << "Part 2: " << p1x + spacing * a << "," << p1y + spacing * b << std::endl;
    }
    return 0;
}