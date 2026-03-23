#include <stdio.h>
#include <string.h>

inline static int str_eq(const char *s1, const char *s2) // インライン関数
{
  return strcmp(s1, s2) == 0;
}

int main(void)
{
  // register 🔗
  // (register記憶域クラス指定子) (register storage-class specifiers)は、対象のオブジェクトへのアクセスを可能な限り高速に行えるように最適化する指示を与得ることができる
  // ただし、処理系はその要求を無視できますし、どの程度の効力を持つかについても処理系定義
  // また、register指定子を使って宣言された変数や仮引数は、そのメモリアドレスを取得することができない
  register int v = 10;
  register int a[] = {0, 1, 2};
  // register static int 変数名;  // コンパイルエラー(registerとおなじ記憶域クラス指定子を同時には使えない)

  // inline 🔗
  // inline (inline関数指定子) (inline function specifier) は関数呼び出しの速度を最適化する指示を与えるもの
  // inline を使うことで、関数の呼び出しを可能な限り高速に行えるように最適化する指示を与えられる
  // ただし、処理系はその要求を無視できますし、どの程度の効力を持つかについても処理系定義
  if (str_eq("abc", "abc"))
  {
    puts("OK");
  }

  if (!str_eq("abc", "ab"))
  {
    puts("OK");
  }

  // restrict 🔗
  // restrict修飾子 (restrict qualifiers) は、ポインタ型に対してのみ適用可能
  // restrict付きポインタが指し示す先のオブジェクトは、この restrict付きポインタを経由する以外の方法では変更されないことを、処理系に教える効果がある
  // ただ、restrict を使っておきながら、この要件を満たしていなかった場合の動作は未定義
  // なので、プログラマーは「この restrict付きポインタを経由する以外の方法では変更されない」ことを間違いなく保証しなければならない
  // つまり、restrict を使うことによって要件を明確に表示できますが、実際には強制力がない
  // 要件を満たさない間違ったコードを書いてもコンパイルエラーにならず、単に未定義の動作を引き起こすため、危険性が高い機能でもある
  int n = 10;
  int *restrict pn = &n; // n の変更は pn経由に限られる
  n = 20;                // 違反（pn 以外の方法で変更）
  *pn = 20;              // OK
}
