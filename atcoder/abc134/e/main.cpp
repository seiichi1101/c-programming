#include <iostream>
#include <vector>
#include <algorithm>

template <class Type>
size_t LIS(const std::vector<Type> &v)
{
  std::vector<Type> dp;

  for (auto &&elem : v)
  {
    auto it = std::upper_bound(dp.begin(), dp.end(), elem);

    if (it == dp.end())
    {
      dp.push_back(elem);
    }
    else
    {
      *it = elem;
    }
  }

  return dp.size();
}

int main()
{
  int N;
  std::cin >> N;
  std::vector<int> A(N);

  for (auto &&a : A)
  {
    std::cin >> a;
  }

  std::reverse(A.begin(), A.end());

  std::cout << LIS(A) << '\n';
}
