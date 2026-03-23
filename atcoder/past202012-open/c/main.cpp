#include <iostream>

int main()
{
  int N;
  std::string ans;
  std::cin >> N;
  char char_set[] = {
      '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
      'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J',
      'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T',
      'U', 'V', 'W', 'X', 'Y', 'Z'};

  while (N >= 36)
  {
    int i = N % 36;
    ans = char_set[i] + ans;
    N /= 36;
  }
  ans = char_set[N] + ans;
  std::cout << ans << '\n';
}
