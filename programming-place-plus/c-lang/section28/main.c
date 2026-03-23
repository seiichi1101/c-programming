#include <stdio.h>

#define PRINT_VALUE(x) printf("%d\n", x)
#define PRINT_NAME_AND_VALUE(name, value) \
  printf("%s: %d\n", name, value)
#define PRINT_EMPTY()

#define ADD(a, b) ((a) + (b))

#define IGNORE_SECOND_ARGS(args1, args2) args1

#define PRINT(v) printf("%s = %d\n", #v, (v))

#define VALUE(number) value##number

int main(void)
{
  // 関数形式マクロ 🔗
  // #define マクロ名(仮引数の並び) 置換後の文字の並び
  // 引数に型は指定出来ない
  // 改行する場合は\n
  // 用途
  //  関数呼出しのコストを避けるため:
  //  型を問わない関数を作るため
  PRINT_VALUE(10);
  PRINT_NAME_AND_VALUE("seiichi", 10);
  PRINT_EMPTY()

  // 1. マクロはプリプロセスによってコードが置換されるだけなので、関数呼び出しのコストを削減できる
  // 2. intでもlongでも同じように扱える
  printf("%d\n", ADD(3, 5));
  printf("%lld\n", ADD(123LL, -340LL));

  // 空の実引数 🔗
  printf("%s\n", IGNORE_SECOND_ARGS("arai", ));

  // #演算子 🔗
  // 置換後の文字の並びの中で、マクロの仮引数の名前の頭に #を付加すると、実引数として渡された内容を文字列にしたものへ置き換え可能
  // この #は、関数形式マクロでのみ使用できる演算子の一種
  PRINT(10);
  int x = 10;
  PRINT(x);

  // ##演算子 🔗
  // 置換後の文字の並びの中で##を使うと、２つの文字の並びを連結可能
  // この##は、マクロでのみ使用できる演算子の一種
  int value1 = 11;
  printf("value1=%d\n", VALUE(1)); // VALUE(1) -> value##1 -> value1 -> 11 と展開される
}
