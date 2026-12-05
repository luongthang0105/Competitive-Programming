#include <algorithm>
#include <fstream>
#include <iostream>
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
  std::ifstream input("Day1.inp");
  int x;
  std::unordered_map<int, int> freqs;
  while (input >> x) {
    freqs[x]++;
  }

  std::vector<std::pair<int, int>> freqsList(freqs.size());
  std::transform(freqs.begin(), freqs.end(), freqsList.begin(),
                 [](const std::pair<int, int> &entry) {
                   return std::make_pair(entry.second, entry.first);
                 });
  sort(freqsList.begin(), freqsList.end());
  int ans = 1;
  auto const leastThree = std::span(freqsList.begin(), 3);
  for (auto const &[_, num] : leastThree) {
    ans *= num;
  }
  std::cout << ans;
}