#include <stdio.h>
#include <stdarg.h>
#include <assert.h>
#include <stdlib.h>

void func(void);

int main(void)
{
  // 再帰呼び出し(recursive call)  🔗
  // スタックオーバーフロー 🔗
  // func();
}

void func(void)
{
  puts("Hello");
  func(); // 自分自身を呼び出す
}
