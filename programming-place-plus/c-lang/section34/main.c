#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  // voidポインタ 🔗
  // int*やchar*と違い、指し示す先にある値がどんな型でも構わないという特殊なポインタ
  int i = 0;
  char c = 'a';
  void *p1 = &i; // int型を指し示せる
  void *p2 = &c; // char型を指し示せる

  // voidポインタは、指し示す先の型の情報が欠如しているため、間接参照ができない
  // printf("%d\n", *p1); // voidなのでエラーになる
  int *pi = p1;
  printf("%d\n", *pi); // 直前でint型になっているのでOK

  // メモリ範囲を特定の値で埋める (memset関数) 🔗
  // 定義: void* memset(void* s, int c, size_t size)
  // s が指し示しているメモリ範囲を先頭として、そこから sizeバイト分の範囲の各バイトに、c の値を埋める
  // s の型が void* であることに注目 -> どんな方でも受け入れる
  int a[5];
  int v;
  memset(a, 0, sizeof(a));
  memset(&v, 0xff, sizeof(v));
  for (size_t i = 0; i < 5; i++)
  {
    printf("%d", a[i]);
  }
  printf("\n");
  printf("%d\n", v);

  memset(a, 100, sizeof(a)); // この場合は、aの各要素に 100 を入れるのではなく、aの各バイト(5size×4byte)=20個に100いれている
  for (int i = 0; i < 5; ++i)
  {
    printf("%d ", a[i]);
  }
  printf("\n");

  // メモリ範囲をコピーする (memcpy関数、memmove関数） 🔗
  // void* memcpy(void* restrict s1, const void* restrict s2, size_t size);
  // void *memmove(void *s1, const void *s2, size_t size);
  // どちらの関数も、s2 で指定したメモリアドレスを起点にして、size で指定したバイト数の分だけ、s1にメモリの内容をコピーする
  //  s1にはコピー先の先頭のメモリアドレスを指定し、戻り値は、s1 がそのまま返される
  //
  // memcpy関数: コピー元とコピー先とで、領域の一部が重なり合っていたとき未定義の動作
  // memmove関数: コピー元とコピー先とで、領域の一部が重なり合っていたとき安全にコピー可能
  // 使い道）配列内の複数の要素をまとめてコピーすること
  // 判断)
  //    別の配列へコピーすることが確定的ならば、効率的だと思われる memcpy関数を選択
  //    そうでないのなら安全な memmove関数を選択するのが無難
  int a1[] = {0, 1, 2, 3, 4, 5};
  memcpy(a1, &a1[3], sizeof(int) * 3); // a[3]～a[5] を a[0]～a[2] へコピー
  for (size_t i = 0; i < 6; i++)
  {
    printf("%d", a1[i]);
  }
  printf("\n");
  int b1[] = {0, 1, 2, 3, 4, 5};
  memmove(b1, &b1[2], sizeof(int) * 4); // b[2]～b[5] を b[0]～b[3] へコピー
  for (size_t i = 0; i < 6; i++)
  {
    printf("%d", b1[i]); // 領域の一部が重なり合っていたとき安全にコピー可能
  }
  printf("\n");

  // メモリ範囲を比較する (memcmp関数） 🔗
  // int memcmp(const void* s1, const void* s2, size_t size);
  // s1 と s2 には、比較したいメモリ範囲の先頭のメモリアドレスを指定し、size は比較する大きさを指定
  int aa1[] = {0, 1, 2, 3, 4};
  int aa2[] = {0, 1, 2, 4, 8};
  printf("%d\n", memcmp(aa1, aa2, sizeof(aa1)));
  memcpy(aa1, aa2, sizeof(aa1));
  printf("%d\n", memcmp(aa1, aa2, sizeof(aa1)));

  // メモリ範囲を探索する (memchr関数） 🔗
  // void *memchr(const void *s, int c, size_t n);
  // メモリ上から、特定の文字を探す
  // s: 探索するメモリの先頭のメモリアドレス
  // c: 探索する文字
  // n: 探索する文字数
  // 戻り値は、発見された場合は、メモリ上のその文字を指すポインタを返し、発見できなかった場合はヌルポインタを返す
  char s[] = "ab\0cdecde"; // ‘\0’ は無視して探索が行える
  const char *p = memchr(s, 'c', sizeof(s));
  if (p == NULL)
  {
    puts("not found.");
  }
  else
  {
    puts(p);
  }
}
