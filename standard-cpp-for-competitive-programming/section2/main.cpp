#include <iostream>

int main()
{
  // コメントの裏技 -- 先頭の/の有無で切り替わる
  //*

  int a = 111;
  std::cout << a;

  /*/

  int b = 222;
  std::cout << b;

  //*/

  // マクロを使って切り替え可能
  // #if 0 と #endif で囲まれた範囲は、コンパイル時に無視される
  // #if 0 を #if 1 に変更することで、無効化したコードを有効化できる
  std::cout << "Hello, C++!\n";
#if 0
	std::cout << "Hello, world!\n";
#endif
  std::cout << "Goodbye, C++!\n";
}
