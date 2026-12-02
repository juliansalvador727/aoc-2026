#include <iostream>
#include <algorithm>
#include <vector>
#include<unordered_map> 
#include<tuple>

int main() {
    std::unordered_map<int,int> count{};
    std::vector<std::tuple<int,int>> arr{};
    int x{};
    while(std::cin>>x && x != -1) {
        count[x]+=1;
    }
    for (const auto& [key, values] : count) {
        arr.push_back({values, key});
    }
    std::make_heap(arr.begin(), arr.end());

    int k = 3;
    std::vector<std::tuple<int,int>> top_k;

    for (int i = 0; i < k && !arr.empty(); ++i) {
        std::pop_heap(arr.begin(), arr.end());
        top_k.push_back(arr.back());
        arr.pop_back();
    }

    int ans = 1;

    for (const auto& [frequency, value] : top_k) {
        ans *= value;
    }

    std::cout << ans << std::endl;
}