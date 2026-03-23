#include <iostream>

bool IsEven(int x)
{
  return (x % 2 == 0);
}

int main()
{
  // 1.2 基本的な使い方
  // 型推論を活用して冗長な型指定を省略できる機能(コンパイル時に型推論を行う)
  auto a = 123;                             // a は int 型
  auto b = 3.14;                            // b は double 型
  auto c = IsEven(12);                      // c は bool 型
  const auto d = 456;                       // d は const int 型
  std::cout << a << '\n';                   // 123
  std::cout << b << '\n';                   // 3.14
  std::cout << std::boolalpha << c << '\n'; // true
  std::cout << d << '\n';                   // 456
}
