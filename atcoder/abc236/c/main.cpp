#include <iostream>
#include <vector>
#include <string>
#include <set>

int main()
{
  int N, M;
  std::cin >> N >> M;

  std::vector<std::string> S(N);
  for (auto &s : S)
  {
    std::cin >> s;
  }

  std::set<std::string> T;
  while (M--)
  {
    std::string s;
    std::cin >> s;
    T.insert(s);
  }

  for (auto s : S)
  {
    if (T.contains(s))
    {
      std::cout << "Yes" << std::endl;
    }
    else
    {
      std::cout << "No" << std::endl;
    }
  }
}
