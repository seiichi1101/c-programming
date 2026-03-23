#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BUFFERING_MODE _IOFBF // フルバッファリング
// #define BUFFERING_MODE _IOLBF // ラインバッファリング
// #define BUFFERING_MODE _IONBF // バッファリング無し

int main(void)
{
  // バッファリングとは 🔗
  // データをいったんどこかに蓄えておき、あるタイミングでまとめて処理する方法のこと
  // ストリームをバッファリングするかどうかに関して、３つの方針のいずれかを取るようになっています。
  // どれを選択するかについては、処理系が決めることになってる
  //    1. フルバッファリング（完全バッファリング） (full buffering)
  //      - ストリームで行われるすべての入出力が、バッファを経由して行われます。
  //      - そして、バッファが一杯になった段階で、バッファに蓄えられているデータを放出するように動作します。
  //    2. ラインバッファリング（行バッファリング） (line buffering) です。
  //        - ストリームで行われるすべての入出力が、バッファを経由して行われます。
  //        - ただし、改行文字が現れた段階で、バッファに蓄えられているデータを放出するように動作します。
  //    3. バッファリング無し (unbuffered)
  //        - ストリームで行われるすべての入出力は、バッファを経由せずに行われます。

  // バッファリングの設定変更 🔗
  // バッファリングの設定を後から変更する
  // setvbuf(stream, buf, _IOFBF, BUFSIZ);
  static char stdin_buf1[BUFSIZ];
  static char stdout_buf1[BUFSIZ];
  if (setvbuf(stdin, stdin_buf1, BUFFERING_MODE, sizeof(stdin_buf1)) != 0)
  {
    fputs("stdin のバッファリングを変更できませんでした。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (setvbuf(stdout, stdout_buf1, BUFFERING_MODE, sizeof(stdout_buf1)) != 0)
  {
    fputs("stdout のバッファリングを変更できませんでした。\n", stderr);
    exit(EXIT_FAILURE);
  }
  char buf1[80];
  printf("文字列を入力してください"); // 改行なし
  fgets(buf1, sizeof(buf1), stdin);
  printf("入力内容：%s\n", buf1);

  // フラッシュ 🔗
  // 任意のタイミングでbufferの内容を放出できる
  // int fflush(FILE* stream);
  static char stdin_buf2[BUFSIZ];
  static char stdout_buf[BUFSIZ];
  if (setvbuf(stdin, stdin_buf2, BUFFERING_MODE, sizeof(stdin_buf2)) != 0)
  {
    fputs("stdin のバッファリングを変更できませんでした。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (setvbuf(stdout, stdout_buf, BUFFERING_MODE, sizeof(stdout_buf)) != 0)
  {
    fputs("stdout のバッファリングを変更できませんでした。\n", stderr);
    exit(EXIT_FAILURE);
  }
  char buf2[80];
  printf("文字列を入力してください"); // 改行なし
  if (fflush(stdout) == EOF)
  {
    fputs("フラッシュに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  fgets(buf2, sizeof(buf2), stdin);
  printf("入力内容：%s\n", buf2);

  // 入力を押し戻す 🔗
  // ungetc関数を使って、文字をストリームへ押し戻すことが可能
  // 押し戻すとは、一度ストリームから出力された値を再度ストリームに戻すこと
  // 押し戻された文字は、次回、そのストリームから読み取りを行ったときに、最初に取り出される
  FILE *fp3 = fopen("test.txt", "r");
  if (fp3 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  int c;
  c = fgetc(fp3); // 1文字目を読み込む a
  printf("%c", c);
  c = fgetc(fp3); // 2文字目を読み込む b
  printf("%c", c);
  ungetc(c, fp3); // 2文字目を押し戻す b
  c = fgetc(fp3); // 押し戻した文字が読み込まれる b
  printf("%c", c);

  if (fflush(stdout) == EOF)
  {
    fputs("フラッシュに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fclose(fp3) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
}
