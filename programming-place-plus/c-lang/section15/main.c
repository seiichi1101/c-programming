#include <stdio.h>

// 整数の入力を受け取る
// 戻り値: 標準入力から整数の入力を受け取り、その値を返す。
int get_input_integer(void)
{
  char s[40];
  fgets(s, sizeof(s), stdin);
  int value;
  sscanf(s, "%d", &value);
  return value;
}

int main(void)
{
  int value = get_input_integer();
  if (value % 2 == 1 && value >= 200 && value < 500)
  {
    printf("OK\n");
  }
}
