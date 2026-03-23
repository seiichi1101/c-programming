#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>

int main()
{
  // std::iota
  // <numeric> ヘッダに含まれる
  // 指定した範囲に、1 ずつ単調増加する値を代入する
  // 「配列の中身を 1, 2, 3, 4, ..., N にセットしたい」という場面で活躍
  //
  // (1) std::iota(it1, it2, value)
  // イテレータ it1 から it2 の範囲の要素に、value から ++ 演算子で単調増加していく値を代入する
  // 計算量: std::distance(it1, it2) に対して O(N)
  //
  // (2) std::ranges::iota(it1, it2, value)
  // イテレータ it1 から it2 の範囲の要素に、value から ++ 演算子で単調増加していく値を代入する
  // 戻り値: iota_result
  // .out には範囲の終端イテレータが格納される
  // .value には最後に代入した値が格納される
  // 計算量: std::distance(it1, it2) に対してO(N)
  //
  // (3) std::ranges::iota(range, value)
  // 範囲 range の要素に、value から ++ 演算子で単調増加していく値を代入する
  // 戻り値: iota_result
  // .out には範囲の終端イテレータが格納される
  // .value には最後に代入した値が格納される
  // 計算量: std::ranges::size(range) に対してO(N)

  // 2.1 配列やコンテナの要素を、1 ずつ単調増加する値に変更する
  std::vector<int> v1(10);
  std::iota(v1.begin(), v1.end(), 0); // 要素を 0, 1, 2, 3, ... に変更する
  for (const auto &elem : v1)
  {
    std::cout << elem << ' '; // 0 1 2 3 4 5 6 7 8 9
  }
  std::cout << '\n';

  // 2.2 a～z までの文字からなる std::string を作る
  std::string s(26, 'a');
  std::iota(s.begin(), s.end(), 'a'); // 要素を 'a', 'b', 'c', ... に変更する
  std::cout << s << '\n';             // abcdefghijklmnopqrstuvwxyz
}
