#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>

int main()
{
  // std::to_string()
  //
  // <string> ヘッダに含まれる
  // int, long long などの整数を std::string に変換する
  // 「とにかく簡単に数値を文字列に変換したい」という場面で活躍
  // std::to_string(n)
  // 整数 n を std::string に変換する
  // 戻り値: std::string
  int n = 123456;

  // 整数を文字列に変換する
  std::string s = std::to_string(n);
  std::cout << s << '\n'; // 123456

  std::ranges::reverse(s);

  std::cout << s << '\n'; // 654321
}
