#include <stdio.h>

void print_values(int v1, int v2, int v3);
void print_values(int v1, int v2, int v3)
{
  printf("%d, %d, %d\n", v1, v2, v3);
}

int main(void)
{
  for (int i = 0; i < 3; i++)
  {
    printf("%d\n", i);
  }

  // 前置インクリメントと後置インクリメントの違い: https://programming-place.net/ppp/contents/c/012.html#pre_post_increments
  int value;
  int result;

  value = 10;
  result = ++value;
  printf("%d, %d\n", value, result);

  value = 10;
  result = value++;
  printf("%d, %d\n", value, result);

  // 実引数の評価順: https://programming-place.net/ppp/contents/c/012.html#arguments_evaluate
  // 左から右に処理されると思っていると、10, 11, 13 の順番で指定しているように思えますが実際にはどれから評価されるかは決まっていません。
  int a = 10;
  print_values(a, ++a, a + 2);
}
