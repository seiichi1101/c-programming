#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

int main(void)
{
  // ポインタとは 🔗
  // メモリアドレスを保存し、その位置にあるものを指し示す（ポイントする）機能
  // メモリアドレス空間は、1バイトごとに番号が振られている
  // ex) 4バイトのint型の変数 num が が使っているメモリアドレスは 1000～1003 になっている

  int num = 15;
  int *p = &num;      // ポインタ型。int* p と書いてもいい。好みの違い
  printf("%d\n", *p); // ここの *p はポインタ型とは違い、間接参照（逆参照）で値を参照している

  // ポインタの使用例 🔗
  int num1 = 1;
  int *p1 = &num1;
  *p1 = 2;              // ポインタの先の実体に2を代入している
  printf("%d\n", num1); // 2

  // メモリアドレスを確認する 🔗
  printf("%p\n", &num);
  printf("%p\n", p1);

  // ヌルポインタ 🔗
  // ポインタが、何も指し示していない状態を作ることが可能
  int *ptr1 = NULL;
  int *ptr2 = NULL;

  // ヌルポインタは、ヌルポインタでないポインタと比較したとき、一致しないことが保証されています
  // また、ヌルポインタ同士を比較した場合は、その実際の型を問わず、必ず一致します。
  assert(ptr1 == ptr2);

  // ヌルポインタは何も指し示していないので、間接演算子を使って間接参照してはなりません。
  // printf("%p\n", *ptr1); // ダメ絶対

  // そのため、ヌルポインタになっている可能性があるときには、チェックする
  int num2 = 2;
  ptr2 = &num2;
  assert(ptr2 != NULL);
  printf("%d\n", *ptr2);

  // またヌル文字とヌルポインタはまったく別物
  char null_char = '\0'; // null文字

  // 配列要素へのポインタ 🔗
  int array[10];
  int *ap1 = &array[3];
  int *ap2 = &array[5];
  if (ap1 < ap2)
  {
    puts("ap1 is lower than ap2");
  }
  else if (ap1 > ap2)
  {
    puts("ap1 is greater than ap2");
  }
  else
  {
    puts("equal");
  }
}
