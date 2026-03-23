#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
  // 数列の長さ N を受け取る
  int N;
  std::cin >> N;

  // 数列 A を受け取る
  std::vector<int> A(N);
  for (auto &a : A)
  {
    std::cin >> a;
  }

  // 数列 A をソートする
  std::sort(A.begin(), A.end());

  // 数列が 1, 2, ... N となっているか判定する
  for (int i = 0; i < N; ++i)
  {
    // なっていない場合
    if (A[i] != (i + 1))
    {
      // No と出力してプログラムを終了する
      std::cout << "No\n";
      return 0;
    }
  }

  // Yes と出力する
  std::cout << "Yes\n";
}
