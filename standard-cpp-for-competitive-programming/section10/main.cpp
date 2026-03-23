#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>

int main()
{
  // std::stoi(), std::stoll(), std::stoull()
  //
  //   <string> ヘッダに含まれる
  // （十進数をはじめとする）文字列を整数に変換する
  // 「文字列を整数に変換したい」「N 進数の文字列を整数に変換したい」という場面で活躍
  //
  // (1) std::stoi(s)
  // 十進数文字列 s を int に変換する
  // 戻り値: int
  //
  // (2) std::stoll(s)
  // 十進数文字列 s を long long に変換する
  // 戻り値: long long
  //
  // (3) std::stoull(s)
  // 十進数文字列 s を unsigned long long に変換する
  // 戻り値: unsigned long long
  //
  // (4) std::stoi(s, nullptr, base)
  // 基数 base の文字列 s を int に変換する
  // 戻り値: int
  // base は 2 から 36 までの整数
  //
  // (5) std::stoll(s, nullptr, base)
  // 基数 base の文字列 s を long long に変換する
  // 戻り値: long long
  // base は 2 から 36 までの整数
  //
  // (6) std::stoull(s, nullptr, base)
  // 基数 base の文字列 s を unsigned long long に変換する
  // 戻り値: unsigned long long
  // base は 2 から 36 までの整数

  // 2.1 文字列を整数に変換する
  std::string s21 = "123";
  int n21 = std::stoi(s21); // 文字列を整数に変換する
  std::cout << n21 << '\n'; // 123
  // 先頭に続く 0 は無視される
  std::cout << std::stoi("000456") << '\n'; // 456

  // 2.2 二進数を整数に変換する
  std::string s22 = "1110";
  int n22 = std::stoi(s22, nullptr, 2); // 二進数を整数に変換する
  std::cout << n22 << '\n';             // 14

  // 2.3 十六進数を整数に変換する
  std::string s23 = "1A";
  int n23 = std::stoi(s23, nullptr, 16); // 十六進数を整数に変換する
  std::cout << n23 << '\n';              // 26

  // 2.4 三十六進数を整数に変換する
  std::string s = "Z0";
  int n = std::stoi(s, nullptr, 36); // 三十六進数を整数に変換する
  std::cout << n << '\n';            // 1260
}
