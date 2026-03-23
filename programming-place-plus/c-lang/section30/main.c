#define NDEBUG
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

// コンパイル時アサート 🔗
// コンパイル時の想定を記述することに置き換えると、コンパイル時アサート(compile - time assert) や静的アサート(static assert) になります。
// コンパイルの時点で判断がつくような想定であれば、その想定がおかしい場合にコンパイルの続行を止めます。
#define STATIC_ASSERT(exp) typedef char static_assert_dummy[exp ? 1 : -1]
typedef int int32;
STATIC_ASSERT(sizeof(int32) == 4);

void print_div_answer(int num, int d);

int main(void)
{
  // 標準エラー 🔗
  // 標準出力と標準エラーの具体的な出力先は、ほとんどすべての環境で「画面」
  // あまり違いが内容に見えるが、いくつか違いがある
  // 1. 標準エラーは直ちに出力される
  //    ほとんどの環境では、標準出力ではバッファリングが有効であり、標準エラーでは無効になっている
  // 2. 出力先が変更できる
  //    標準出力と標準エラーを使い分けるようにプログラムを作っておけば、エラーメッセージだけを別の場所（ファイルなど）に書き出して取っておくとかできる

  // fputs関数 🔗
  fputs("Hello.\n", stderr); // 標準エラーへ出力
  fputs("Hello.\n", stdout); // 標準出力へ出力
  print_div_answer(1, 1);
  print_div_answer(1, 0);

  // fprintf関数 🔗
  fprintf(stderr, "%d\n", 1);
  fprintf(stdout, "%d\n", 1);

  // アサート 🔗
  // アサートはマクロ
  // アサートの場合には、想定している状況どおりでなかったとき、通常はプログラムの実行を終了させます。
  // アサートと、エラーを返す方法とを使い分ける基準の１つは、エラーから復帰できる可能性があるかどうかです。アサートでは、プログラムの実行は止めることが原則であり、復帰はしません。
  assert(1 > 0);

  // assertマクロ 🔗
  // 1. 以下の内容を標準エラーへ出力する（形式は処理系定義）
  //    条件式を文字列化したもの
  //    __FILE__、__LINE__、__func__ の結果
  // 2. abort関数を呼び出して、プログラムを異常終了させる
  assert(0 > 0); // NDEBUGを定義しているので、((void)0) に置換されて、無視される

  // ビルド構成と最適化 🔗
  // NDEBUGマクロを定義するかどうかは、開発中なのでデバッグ機能を有効にするか、本番に向けた完成版なのでデバッグ機能を無効にするか、の違い

  // 実行を終了させる 🔗
  // 異常終了 (abort関数)
  // assertでも使われているやつ
  // abort();
  // 正常終了（exit関数）
  exit(EXIT_SUCCESS); // 0
  exit(EXIT_FAILURE); // 1

  // 独自のアサート 🔗
  // 自分で都合の良い仕様のアサートマクロを作ることも可能ですし、実際、よく行われています。
#ifdef NDEBUG
#define myassert(b, str)
#else
#define myassert(b, str)                                                                          \
  if (!(b))                                                                                       \
  {                                                                                               \
    fprintf(stderr, "assert: %s \n%s\n%s Line:%d (%s)\n", #b, str, __FILE__, __LINE__, __func__); \
    abort();                                                                                      \
  }
#endif
  myassert(1 == 0, "this is not acceptable.")
}

void print_div_answer(int num, int d)
{
  if (d == 0)
  {
    fputs("Divide by zero!\n", stderr);
  }
  else
  {
    printf("%d\n", num / d);
  }
}
