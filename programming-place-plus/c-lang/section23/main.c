#include <stdio.h> // プリプロセスによって、stdio.h の中身がここに取り込まれる

int main(void)
{
  // プリプロセッサ
  // ソースファイルをコンパイルする処理の手前の、プリプロセス（前処理）(preprocess)のプログラムのことを指す
  // コンパイルを実行するプログラムのことをコンパイラというように、プリプロセスを実行するプログラムのことを、(preprocessor) と呼ぶ
  // プリプロセッサがコンパイラの一部か、もしくは独立しているかはコンパイラによって異なるが、いずれにせよ独立した仕組みと考えておくのがいい

  // 例)
  // /**/などのコメントは空白で置き換えられる
  // # で始まるプリプロセッサディレクティブが処理され、ソースコードに変化が起こる
  //    #include であれば、指定したヘッダの内容がそのままその行に取り込まれる
  //    #define であれば、ソースコード上の特定の文字の並びを、別の特定の文字の並びに置き換える。これをマクロ置き換え（マクロ置換） (macro replacement) と呼ぶ

#define COUNT 5
  printf("COUNT is %d\n", COUNT); // プリプロセスによって、printf("COUNT is %d\n", 5); に置換される

// #define 🔗
// ちなみに、マクロ置換は強力過ぎて、とんでもないことも可能になってしまうので注意必要
// 下記のマクロは、ソースコード上に現れる int が float に置換されてしまう
#define int float

// マクロを無効化する(#undef) 🔗
// マクロの無効化
#undef int

// 分岐 (#if、#elif、#else、#endif) 🔗
// 条件コンパイル (conditional compilation)
// プリプロセスの中で分岐構造を作る方法があり、コンパイルする部分としない部分を作れる
#define PROGRAM_MODE 1
#if PROGRAM_MODE == 0
  puts("program mode 0.");
#elif PROGRAM_MODE == 1
  puts("program mode 1.");
#else
// #errorはエラーを発生させ、プリプロセスを強制終了できる
#error "program mode is unknown.\n";
#endif

// マクロによる分岐(#ifdef、 #ifndef、defined) 🔗
#define MY_MACRO
#ifdef MY_MACRO
  puts("MY_MACRO is defined.");
#else
  puts("MY_MACRO is not defined.");
#endif

  // 空指令 🔗
  // #記号だけしかない行のこと
  // ソースコードが見づらくなりがちな場合に、行間を空ける目的で利用
#
#
}
