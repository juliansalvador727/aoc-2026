#include <iostream>
#include <iterator>
#include <string>
#include <unordered_map>
#include <cmath>

int main() {
    std::string s;

    int ans = 0;

    while (std::cin>>s && s != "DONE") {
        int str_len = size(s);
        for (int i = 1; i <= str_len; ++i) {
            std::string pattern(i, '?');
            bool matches = true;

            for (int j = 0; j < str_len; ++j) {
                if (s[j] == '?') {
                    continue;
                }
                int pos = j % i;

                if (pattern[pos] == '?') {
                    pattern[pos] = s[j];
                } else if (pattern[pos] != s[j]) {
                    matches = false;
                    break;
                }
            }
            if (matches) {
                ans += i;
                break;
            }
        }
    }
    std::cout << ans << std::endl;

}