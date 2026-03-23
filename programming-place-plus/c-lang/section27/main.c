#include <stdio.h>

int main(void)
{
  // 式 (expression) と文 (statement) 🔗
  // a=b 代入式 (assignment expression)
  // ブロックの末尾（}）で終わる複合文 (compound statement)
  // 末尾に ; を付けた文は、式文 (expression statement)
  // 他の式の一部になっていない式は、完全式（完結式） (full expression)
  // 完全式の一部になっている式を、部分式 (subexpression)

  // 副作用 🔗
  // 式を評価した結果、変数の値が変化したり、ファイルに変更が加わったりするといった変化が起こることを、副作用(side effect) という
  // 式が起こす副作用は、ある時点をもって完了（確定）されます。この「ある時点」のことを、副作用完了点 (sequence point)という

  // void式 🔗
  // void式を他の型へキャストすることは出来ないが、呼び出し側で void型へキャストすると全体として void式にすることはできる
  // (void)f(); これは、戻り値を捨てている

  // 左辺値 🔗
  // 結果の型が、オブジェクト型 (object type) か、void 以外の不完全型 (incomplete type) になる式を左辺値 (lvalue) という
  // https://programming-place.net/ppp/contents/c/appendix/types.html

  // 同じ型の変数をまとめて宣言する 🔗
  int i, j, k;
  int i = 1, j = 1, k = 1;
  int i, j = 1, k; // iとkは未初期化

  // カンマ演算子 🔗
  // カンマ演算子 (comma operator) を使って複数の式を連結できる
  for (int i = 0, j = 20; i < j; ++i, --j)
  {
    printf("%d %d\n", i, j);
  }
}
