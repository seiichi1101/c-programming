#include <stdio.h>

int main(void)
{
  puts("Please enter the three integers.");
  char input_string[60];
  fgets(input_string, sizeof(input_string), stdin);

  // 整数を取り出す
  int num1;
  int num2;
  int num3;
  sscanf(input_string, "%d%d%d", &num1, &num2, &num3);

  printf("%d %d %d\n", num1, num2, num3);
}
