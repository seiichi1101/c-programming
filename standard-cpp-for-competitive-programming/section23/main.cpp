#include <iostream>
#include <vector>
#include <algorithm> // std::lower_bound()

/// @brief 最長増加部分列（LIS）の長さを返します（狭義単調増加）
/// @tparam Type 数列の要素の型
/// @param v 数列
/// @return 最長増加部分列（LIS）の長さ
/// @note 1.1 最長増加部分列の長さの取得（狭義単調増加）
/// @see https://zenn.dev/reputeless/books/standard-cpp-for-competitive-programming/viewer/lis
template <class Type>
size_t LIS(const std::vector<Type> &v)
{
  std::vector<Type> dp;

  for (const auto &elem : v)
  {
    // elem以下の値を探索する
    // dpはソートされており、std::lower_boundは２分探索をするためここはO(logN)になる
    auto it = std::lower_bound(dp.begin(), dp.end(), elem);

    if (it == dp.end())
    {
      // 自分以下の値がない場合は、末尾に追加
      dp.push_back(elem);
    }
    else
    {
      // 自分以下の値があった場合は、そいつを上書き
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
  for (auto &a : A)
  {
    std::cin >> a;
  }

  // 1. 最長増加部分列 (LIS) のテンプレート
  // 数列に対してその部分列であって増加列であるものを増加部分列といい、増加部分列のうち長さが最大なものを最長部分増加列といいます

  // 1.1 最長増加部分列の長さの取得（狭義単調増加）
  // O(n log n)
  std::cout << LIS(A) << '\n';
}
