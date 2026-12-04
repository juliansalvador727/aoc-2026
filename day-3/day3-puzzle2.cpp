#include <string>
#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<char>> grid;
    std::string line;

    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            grid.emplace_back(line.begin(), line.end());
        }
    }

    int rows = grid.size();
    int cols = grid[0].size();
    int ans = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c]=='#'){
                for (int dr = 0; dr <= c && r + dr < rows; ++dr) {
                    for (int dc = 1; c + dc < cols && r + dr + dc < rows; ++dc) {
                        if (grid[r+dr][c+dc] == '#' && grid[r+dc][c-dr] == '#' && grid[r + dr + dc][c + dc - dr] == '#') {
                            ++ans;
                        }
                    }
                }
            }
        }
    }

    std::cout << ans << std::endl;
}