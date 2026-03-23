#include <stdio.h>
#include <limits.h>

// 型名を文字列で返すマクロ
#define TYPE_NAME(x) _Generic((x),            \
    int: "int",                               \
    long: "long",                             \
    long long: "long long",                   \
    unsigned int: "unsigned int",             \
    unsigned long: "unsigned long",           \
    unsigned long long: "unsigned long long", \
    default: "other")

int main(void)
{
  int si = -1;
  unsigned int ui = 30;

  // 暗黙的な型変換
  if (si < ui)
  {
    puts("ok");
  }
  else
  {
    puts("error");
  }

  // 明示的な型変換（キャスト）
  if (si < (int)ui)
  {
    puts("ok");
  }
  else
  {
    puts("error");
  }

  // 整数拡張(integer promotion) 🔗
  // ルール: int よりもランクの低い整数型に対して演算をおこなうときには、演算に先立って、int以上のランク（整数変換の順位 (integer conversion rank)）の型に変換される
  // 目的: 演算途中で型の限界値を超えてしまい、正しい結果が得られないことを防ぐため

  // ランク
  // 1. long long int、unsigned long long int
  // 2. long int、unsigned long int
  // 3. int、unsigned int
  // 4. short int、unsigned short int
  // 5. char、signed char、unsigned char
  // 6. _Bool

  // 整数拡張の対象になるのは、int よりもランクが低い型なので、この表で 4～6 にあたる型です。
  signed char sc1 = 100;
  signed char sc2 = 20;
  printf("sc1 + 1 = %s\n", TYPE_NAME(sc1 + 1));     // sc1はint型に整数拡張されてから計算する
  printf("sc1 + sc2 = %s\n", TYPE_NAME(sc1 + sc2)); // sc1、sc2 は int型に整数拡張されてから計算する
  printf("sc1 * sc2 = %s\n", TYPE_NAME(sc1 * sc2)); // sc1、sc2 は int型に整数拡張されてから計算する

  // 通常の算術変換 🔗
  // ルール: オペランドが２つある演算子で、それぞれが異なる算術型(arithmetic type) の場合には、両者の型を揃える型変換を行ってから、演算が行われる
  // この型変換は、通常の算術変換(usual arithmetic conversions) と呼ばれる以下の流れにしたがって行われる

  // 1. 一方のオペランドが実浮動小数点型なら、他方を浮動小数点型に変換する
  // 2. 両方のオペランドに、整数拡張をおこなう
  // 3. この時点で両方の型が同じなら終了。異なっていたら、以下を順番に判定し、該当したところで終了
  //   3a. 両方とも signed、あるいは両方とも unsigned である場合、ランクが低い側が、ランクが高い側の型に変換される
  //   3b. unsigned の側のランクが signed の側のランク以上の場合、signed の側が unsigned の側の型に変換される
  //   3c. signed の側の型が、unsigned の側の型で表現できるすべての値を表現できるのなら、unsigned の側が signed の型に変換される
  //   3d. 両方とも、signed の側の型に対応する unsigned な型に変換される
  int a = 100;
  unsigned char b = 50;
  long int c = 100000;

  printf("a * b = %s\n", TYPE_NAME(a * b)); // a(int) * b(unsigned char) -> a(int) * b(int:整数拡張) -> int
  printf("a * c = %s\n", TYPE_NAME(a * c)); // a(int) * c(long int) -> a(long int:型変換) * c(long int) -> long
  printf("b * c = %s\n", TYPE_NAME(b * c)); // b(unsigned char) * c(long int) -> b(int:整数拡張) * c(long int) -> b(long int:型変換) * c(long int) -> long
}
