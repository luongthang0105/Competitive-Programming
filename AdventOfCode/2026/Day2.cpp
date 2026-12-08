#include <fstream>
#include <iostream>
#include <unordered_map>

std::unordered_map<char, int> charMap{
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};
std::string program;

int get_distance(char a, char b) {
  int distance = charMap[a] - charMap[b];
  return distance <= 0 ? distance + 6 : distance;
}

void part1(std::string input_program) {
  int total_distance = 0;
  char last_char = 'r';
  for (const char &c : input_program) {
    total_distance += get_distance(c, last_char);
    last_char = c;
  }
  std::cout << total_distance;
}

void part2() {
  std::unordered_map<char, int> chars_freq;
  for (const auto &c : program) {
    chars_freq[c]++;
  }
  std::string rearranged = "";
  char last_color = 'r';
  while (!chars_freq.empty()) {
    int furthest_distance = 0;
    char furthest_color;

    for (const auto &[color, _] : charMap) {
      if (!chars_freq.contains(color))
        continue;

      int distance = get_distance(color, last_color);
      if (furthest_distance < distance) {
        furthest_color = color;
        furthest_distance = distance;
      }
    }

    for (int i = 0; i < chars_freq[furthest_color]; ++i)
      rearranged.push_back(furthest_color);

    last_color = furthest_color;
    chars_freq.erase(furthest_color);
  }
  // std::cout << rearranged;
  part1(rearranged);
}
int main() {
  std::ifstream input{"Day2.inp"};
  input >> program;

  // part1(program);
  part2();
}