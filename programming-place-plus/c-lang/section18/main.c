#include <stdio.h>

int main(void)
{
  // 整数定数の先頭に 0 を付加すると、その整数を 8進数とみなします
  int octal = 011;
  printf("%o\n", octal);
  printf("%d\n", octal);

  // 整数定数の先頭に 0x または 0X を付加すると、その整数を 16進数とみなします
  int hex = 0x11;
  printf("%x\n", hex);
  printf("%d\n", hex);

  // 符号なし整数（0以上の整数）
  unsigned int usize1 = 11u;
  unsigned usize2 = 11u;
  printf("%u\n", usize1);
  printf("%d\n", usize1);
  printf("%u\n", usize2);
  printf("%d\n", usize2);
}
