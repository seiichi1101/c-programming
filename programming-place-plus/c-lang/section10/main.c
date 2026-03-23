#include <stdio.h>

// 「マクロ名」を定数の代わりとして使用
#define PROGRAM_VERSION 1
#define PROGRAM_TITLE "Hello, World Program"

int main(void)
{
  // 1 マクロ名を使う
  printf("%s ver.%d\n", PROGRAM_TITLE, PROGRAM_VERSION);
  printf("\n");
  puts("Hello, World");

  // constを使う
  // immutable
  const int program_version = 1;
}
