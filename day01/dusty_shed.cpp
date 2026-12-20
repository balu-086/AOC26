#include <fstream>
#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <cstdlib>

bool cmp(std::pair<std::string, int>& a, std::pair<std::string, int>& b) {
  return a.second > b.second;
}

int main(int argc, char **argv) {
  if(argc != 2) {
    std::cerr << "usage: dusty_shed <input-filename>" << std::endl;
    return EXIT_FAILURE;
  }

  std::string filename = std::string(argv[1]);
  std::ifstream istrm(filename);

  if(!istrm.is_open()) {
    std::cerr << "failed to open " << filename << std::endl;
    return EXIT_FAILURE;
  }

  char line[128];
  std::map<std::string, int> id_count;

  while(!istrm.eof()) {
    istrm.getline(line, 100);

    if(istrm.fail()) { 
      std::cerr << "error while reading" << std::endl;
      return EXIT_FAILURE;
    }

    ++id_count[line];
  }

  istrm.close();

  std::vector<std::pair<std::string, int>> vec;

  // Copy all key-value-pairs as pair into a vector
  for(auto& it: id_count) {
    vec.push_back(it);
  }

  // Sort the vector with values decreasing
  std::sort(vec.begin(), vec.end(), cmp);

  int ans = 1;
  // First three elements are the most common ids
  for(int i = 0; i < 3; i++) {
    ans *= std::stoi(vec[i].first);
  }

  std::cout << "Answer part 1: " << ans << std::endl;

  // Part Two
  ans = 1;
  // Last three elements are the least common ids
  for(int i = vec.size()-1; i > vec.size()-4; i--) {
    ans *= std::stoi(vec[i].first);
  }

  std::cout << "Answer part 2: " << ans << std::endl;

  return EXIT_SUCCESS;
}
