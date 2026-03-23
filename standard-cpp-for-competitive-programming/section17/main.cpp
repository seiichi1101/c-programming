#include <string>
#include <algorithm>
#include <stdexcept>
#include <iostream>

/// @brief 数値を指定した基数の文字列表現に変換します。
/// @param n 変換する数値
/// @param base 基数（2～36）
/// @return 変換後の文字列。0 は "0" を返します。
/// @throw std::invalid_argument 基数が範囲外の場合
/// @note 変換後の最大桁数は 64 桁（base が 2 の場合）
/// @note 出典:『競プロのための標準 C++』
[[nodiscard]]
constexpr std::string ToBaseN(unsigned long long n, const unsigned int base)
{
  if ((base < 2) || (36 < base))
  {
    throw std::invalid_argument{"base must be in the range [2, 36]."};
  }

  constexpr char Digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  std::string s;

  do
  {
    s.push_back(Digits[n % base]);
    n /= base;
  } while (n);

  std::ranges::reverse(s);
  return s;
}

int main()
{
  // 1. 実装
  // 1.1 整数を N 進数の文字列に変換する
  int n11 = 1101;
  std::string s11 = ToBaseN(1101, 16);
  std::cout << s11 << '\n';

  // 1.2 N 進数文字列を整数に変換する
  std::string s12 = "FF00";              // 16 進数文字列
  int n12 = std::stoi(s12, nullptr, 16); // 文字列を整数に変換する
  std::cout << n12 << '\n';              // 65280

  // 1.3 N 進数文字列を M 進数文字列に変換する
}
