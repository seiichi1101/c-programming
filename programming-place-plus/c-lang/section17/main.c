#include <stdio.h>

int main(void)
{
  const int num1 = 30;
  const int num2 = 10;
  char str[40];
  int input;

  // 加算
  printf("%d + %d = \?\n", num1, num2);
  fgets(str, sizeof(str), stdin);
  sscanf(str, "%d", &input);
  if (input != num1 + num2)
  {
    goto incorrect;
  }

  // 減算
  printf("%d - %d = \?\n", num1, num2);
  fgets(str, sizeof(str), stdin);
  sscanf(str, "%d", &input);
  if (input != num1 - num2)
  {
    goto incorrect;
  }

  // 乗算
  printf("%d * %d = \?\n", num1, num2);
  fgets(str, sizeof(str), stdin);
  sscanf(str, "%d", &input);
  if (input != num1 * num2)
  {
    goto incorrect;
  }

  // 除算
  printf("%d / %d = \?\n", num1, num2);
  fgets(str, sizeof(str), stdin);
  sscanf(str, "%d", &input);
  if (num2 == 0)
  { // ゼロ除算への対応
    if (input != 0)
    {
      goto incorrect;
    }
  }
  else
  {
    if (input != num1 / num2)
    {
      goto incorrect;
    }
  }

  puts("Very good!");
  return 0; // 下に進んでしまわないように、return文で終了させる

incorrect: // ここには、途中で問題に間違えた場合にジャンプしてくる
  puts("Miss.");
}
