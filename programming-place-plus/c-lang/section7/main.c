#include <stdio.h>
#include <string.h>

int main(void)
{
  // 代入と型: https://programming-place.net/ppp/contents/c/007.html#assignment

  int value;
  char message[40];

  // OK. int型の変数に整数を代入できる
  value = 100;

  // 注意。int型の変数に文字列を代入できてしまう
  // この代入が許されてしまうのは、文字列リテラルが char の配列であり、配列はポインタへ暗黙的に型変換でき、ポインタは整数なので int型の変数に代入できるからです。
  // value = "Hello";

  // エラー。char型の配列に、整数を代入できない
  // message = 100;

  // エラー. char型の配列に、文字列を代入できない
  // message = "Hello";

  // strcpy関数

  char s1[40];
  char s2[40];

  strcpy(s1, "Hello");
  puts(s1);

  strcpy(s2, s1);
  puts(s2);

  // 代入式の連結: https://programming-place.net/ppp/contents/c/007.html#assignment_sequence
  value = 10;
  int value2 = 20;
  int value3 = 30;

  value = value2 = value3;

  printf("%d %d %d\n", value, value2, value3);

  // 複合代入演算子: https://programming-place.net/ppp/contents/c/007.html#compound_assignment_operator

  value = 10;

  value += 20;
  value -= 10;
  value *= 3;
  value /= 2;
  value %= 4;
  printf("%d\n", value);
}
