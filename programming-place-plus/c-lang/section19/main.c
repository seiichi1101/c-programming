#include <stdio.h>
#include <limits.h>

int main(void)
{
  // see: https://programming-hiroba.com/c-integer/
  // 各標準整数が何ビットなのかは処理系に依存する
  // ちなみに「C言語の処理系」とは、C言語で書かれたプログラムをコンパイル、リンク、実行可能な形式に変換するための一連のツール群（コンパイラ、リンカ、ライブラリなど）のこと

  printf("sizeof(char)      = %zu bytes, %zu bits\n", sizeof(char), sizeof(char) * CHAR_BIT);
  printf("sizeof(short)     = %zu bytes, %zu bits\n", sizeof(short), sizeof(short) * CHAR_BIT);
  printf("sizeof(int)       = %zu bytes, %zu bits\n", sizeof(int), sizeof(int) * CHAR_BIT);
  printf("sizeof(long)      = %zu bytes, %zu bits\n", sizeof(long), sizeof(long) * CHAR_BIT);
  printf("sizeof(long long) = %zu bytes, %zu bits\n", sizeof(long long), sizeof(long long) * CHAR_BIT);

  printf("char: (MIN)%d  (MAX)%d\n", CHAR_MIN, CHAR_MAX);
  printf("signed char: (MIN)%d  (MAX)%d\n", SCHAR_MIN, SCHAR_MAX);
  printf("unsigned char: (MIN)%d  (MAX)%d\n", 0, UCHAR_MAX);
  printf("short: (MIN)%d  (MAX)%d\n", SHRT_MIN, SHRT_MAX);
  printf("unsigned short: (MIN)%d  (MAX)%d\n", 0, USHRT_MAX);
  printf("int: (MIN)%d  (MAX)%d\n", INT_MIN, INT_MAX);
  printf("unsigned int: (MIN)%u  (MAX)%u\n", 0U, UINT_MAX);
  printf("long: (MIN)%ld  (MAX)%ld\n", LONG_MIN, LONG_MAX);
  printf("unsigned long: (MIN)%lu  (MAX)%lu\n", 0UL, ULONG_MAX);
  printf("long long: (MIN)%lld  (MAX)%lld\n", LLONG_MIN, LLONG_MAX);
  printf("unsigned long long: (MIN)%llu  (MAX)%llu\n", 0ULL, ULLONG_MAX);

  // 型の別名 (typedef): https://programming-place.net/ppp/contents/c/019.html#typedef
  typedef int money_type;
  typedef int amount_type;
  amount_type cost = 123;
  amount_type amount = 456;
}
