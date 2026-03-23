#include <stdio.h>
#include <stdbool.h>

int main(void)
{
  // _Boolとboolは一緒
  _Bool b1 = 1;
  printf("%d\n", b1);
  // falseの実体はstdboolのマクロ名で定義された0
  b1 = false;
  printf("%d\n", b1);
  // C では 整数値を _Bool へ代入すると、0 以外の値はすべて 1（真）に変換 される
  b1 = 2;
  printf("%d\n", b1);

  char text[] = "I am a programmer.";
  printf("size: %ld\n", sizeof(text));
}
