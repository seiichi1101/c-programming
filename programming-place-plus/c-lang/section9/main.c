#include <stdio.h>

void func1(int value);
void func1(int value)
{
  printf("%d\n", value);
}

int main(void)
{
  func1(100);
  // func2(200); // コンパイルエラー。宣言が見えない

  // main関数の戻り値の型は原則として int型
  // ほかの型が使える可能性はありますが、それは処理系定義
  // また、main関数にかぎっては、戻り値の型が void でなくても return文を省略可能
  // 関数の末尾に return 0;があるかのように扱われる

  // 【上級】main関数の戻り値が int型の場合に、main関数を終了することは、戻り値を実引数として exit関数を呼び出すことと同じ
  return 0;
}

void func2(int value);
void func2(int value)
{
  printf("%d\n", value);
  return 0;
}
