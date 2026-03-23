#include <stdio.h>

int main(void)
{
  // array
  int array1[] = {0, 1, 2, 3, 4};
  const size_t size = sizeof(array1) / sizeof(array1[0]); // 40byte / 4byte

  for (int i = 0; i < size; ++i)
  {
    printf("%d ", array1[i]);
  }
  printf("\n");

  // 可変長配列 (variable length array、VLA)
  // 可変長配列の要素数は、その宣言を行っている箇所に処理が到達したときに、式を評価して決定します。
  // １度確定した要素数は変化しませんが、同じ宣言を何度も通過する場合、そのたびに異なる要素数になる可能性はあります。
  // なお、要素数は 0 より大きい正の整数にならなければなりません。

  char buf[40];
  int data_num;
  fgets(buf, sizeof(buf), stdin);
  sscanf(buf, "%d", &data_num);
  // データ件数が 0件以下なら終了
  if (data_num <= 0)
  {
    return 0;
  };

  // 件数に合わせた大きさの可変長配列を宣言
  int data_array[data_num];

  // 要素指示子 🔗(designated initializer)
  // 列の特定の要素を選んで初期値を与えられます
  int array2[10] = {
      [0] = 10,
      [10 - 1] = 99};
  for (size_t i = 0; i < 10; i++)
  {
    printf("%d ", array2[i]);
  };
  printf("\n");

  // 複合リテラル 🔗
  // 複合リテラルを関数内で使った場合、生成されたオブジェクトは、記述した位置を囲むブロック内でだけ有効であり、自動記憶域期間（第２２章）をもちます。
  // 一方、関数の外側で使った場合は、静的記憶域期間（第２２章）をもちます。
  // 複合リテラルによって生成されたオブジェクトは配列型ですから、その値を代入する際には、ポインタ型に変換されます。
  // そのため、変数に受け取るのならポインタ型で受け取らなければなりません。
  int *pa;
  pa = (int[]){0, 1, 2, 3};
  for (int i = 0; i < 4; ++i)
  {
    printf("%d\n", pa[i]);
  }
}
