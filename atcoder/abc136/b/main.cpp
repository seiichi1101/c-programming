#include <iostream>
#include <cmath>

int main(void)
{
  int N;
  int ANS = 0;
  std::cin >> N;
  std::string s = std::to_string(N);
  for (int i = 1; i <= N; ++i)
  {
    if ((std::to_string(i).size() % 2) == 1)
    {
      ++ANS;
    }
  }

  std::cout << ANS << std::endl;
  return 0;
}
