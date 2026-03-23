#include <iostream>
#include <set>
#include <algorithm>
#include <vector>

int main()
{
  // std::fill
  // 指定した範囲のすべての要素に、指定した値を代入する
  //
  // (1) std::fill(it1, it2, value)
  // イテレータ it1 から it2 の範囲の要素に、値 value を代入する
  // 計算量: std::distance(it1, it2) に対して O(N)
  //
  // (2) std::ranges::fill(it1, it2, value)
  // イテレータ it1 から it2 の範囲の要素に、値 value を代入する
  // 戻り値: 範囲の終端イテレータ
  // 計算量: std::distance(it1, it2) に対して O(N)
  // C++20～
  //
  // (3) std::ranges::fill(range, value)
  // 範囲 range の要素に、値 value を代入する
  // 戻り値: 範囲の終端イテレータ
  // 計算量: std::ranges::size(range) に対して O(N)
  // C++20～

  // 2.1 配列やコンテナの要素をすべて、指定した値に変更する
  std::string s = "hello";
  std::ranges::fill(s, 'a');
  std::cout << s << '\n'; // aaaaa

  std::vector<int> v = {1, 2, 3, 4, 5};
  std::ranges::fill(v, -1);
  for (const auto &elem : v)
  {
    std::cout << elem << ' '; // -1 -1 -1 -1 -1
  }
  std::cout << '\n';

  int a[] = {1, 2, 3, 4, 5};
  std::ranges::fill(a, -1);
  for (const auto &elem : a)
  {
    std::cout << elem << ' '; // -1 -1 -1 -1 -1
  }
  std::cout << '\n';

  // 2.2 配列やコンテナの一部範囲の要素をすべて、指定した値に変更する
  std::vector<int> v2 = {1, 2, 3, 4, 5};
  std::ranges::fill(v2.begin(), (v2.begin() + 3), -1); // 先頭 3 つの要素を -1 に変更する
  for (const auto &elem : v2)
  {
    std::cout << elem << ' '; // -1 -1 -1 4 5
  }
  std::cout << '\n';

  int a2[] = {1, 2, 3, 4, 5};
  std::ranges::fill(std::begin(a2), (std::begin(a2) + 3), -1);
  for (const auto &elem : a2)
  {
    std::cout << elem << ' '; // -1 -1 -1 4 5
  }
  std::cout << '\n';

  // 3.1 すべての要素が同じ std::string を新しく作る
  std::string s3(5, 'a');  // 5 個の 'a' からなる std::string を作成する
  std::cout << s3 << '\n'; // aaaaa

  // 3.2 すべての要素が同じ std::vector を新しく作る
  std::vector<int> v3(5, -1); // 5 個の -1 からなる std::vector を作成する
  for (const auto &elem : v3)
  {
    std::cout << elem << ' '; // -1 -1 -1 -1 -1
  }
  std::cout << '\n';
}
