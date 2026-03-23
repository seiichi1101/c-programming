#include <stdio.h>
#include <stdarg.h>
#include <assert.h>
#include <stdlib.h>
#include <time.h>

struct S_tag
{
  int num;
  double d;
  char str[10];
} s;

union U_tag
{
  int num;
  double d;
  char str[10];
} u;

union Data_tag
{
  int num;
  char c[4];
};

union US_tag
{
  struct
  {
    int a;
    int b;
  } v1;
  struct
  {
    double a;
    double b;
  } v2;
};

int main(void)
{
  // 共用体 🔗
  // あるメモリ領域を、異なる型の値を表現するために使える
  // structの場合は、各メンバのsizeとpaddingがメモリを領域を利用する
  // unionの場合は、全メンバが同じメモリ領域を利用する
  // unionのメンバーはどれか１つだけ利用できて、かつサイズはメンバの中の一番大きいsize+paddingになる
  printf("struct: %zu\n", sizeof(struct S_tag)); // 32byte ( | num(4) | padding(4) | double(8) | char(10) | padding(6) |)
  printf("union: %zu\n", sizeof(union U_tag));   // 16byte (| char(10) | padding(6) |)

  // 共用体変数の初期化 🔗
  union Data_tag data1 = {123};
  union Data_tag data2 = data1;
  // static union Data_tag data2 = data1;  // コンパイルエラー（自動記憶域期間を持たないため

  // 要素指示子 🔗
  // 要素指示子を使うと、特定のメンバを選んで初期値を与えることが可能
  union Data_tag data3 = {.c = "abcd"};
  printf("%c%c%c%c\n", data3.c[0], data3.c[1], data3.c[2], data3.c[3]);

  // 構造体を含む共用体 🔗
  union US_tag us1 = {{10, 20}};
  printf("%d %d\n", us1.v1.a, us1.v1.b);
  us1.v2.a = 3.5;
  us1.v2.b = 5.5;
  printf("%lf %lf\n", us1.v2.a, us1.v2.b);

  union US_tag us2 = {.v2 = {3.5, 5.5}}; // 要素指示子
  printf("%lf %lf\n", us2.v2.a, us2.v2.b);
}
