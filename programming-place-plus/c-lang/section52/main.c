#include <stdio.h>
#include <stdarg.h>
#include <assert.h>
#include <stdlib.h>

void print(const char *format, ...);
void output_log(FILE *fp, const char *str, ...);

int main(void)
{
  // 可変個引数 🔗
  print("c", 'a');
  print("ds", 42, "hello");

  // va_list を利用した標準ライブラリ関数 🔗
  FILE *fp = fopen("log.txt", "a");
  if (fp == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  int value0 = -100;
  int value1 = 100;
  output_log(fp, "test message\n");
  output_log(fp, "value0: %d  value1: %d\n", value0, value1);
  if (fclose(fp) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }

  // 可変個引数マクロ 🔗
}

/*
    標準出力へ任意の個数・型の値を出力する
*/
void print(const char *format, ...)
{
  va_list args;           // 可変長引数を扱うためのデータ型（マクロ）
  va_start(args, format); // argsは可変長引数の最初の要素(format)を指すように設定
  for (const char *p = format; *p != '\0'; ++p)
  {
    switch (*p)
    {
    case 'd':
      printf("%d ", va_arg(args, int)); // argsは次のintを指すように設定
      break;
    case 'f':
      printf("%lf ", va_arg(args, double));
      break;
    case 'c':
      printf("%c ", va_arg(args, int)); // char ではなく int
      break;
    case 's':
      printf("%s ", va_arg(args, const char *));
      break;
    default:
      assert(!"不正な変換指定");
      break;
    }
  }
  printf("\n");
  va_end(args); // va_list の使用を終了（必ず呼ぶ）
}

/*
    標準出力と、任意のファイルへ出力
    引数：
        fp:     出力先ファイルのポインタ。
        str:    出力するメッセージ。

    出力形式は、printf関数と同様。
    引数fp の指定に関わらず、標準出力へは出力される。
    引数fp がヌルポインタの場合は、標準出力にのみ出力する。
*/
void output_log(FILE *fp, const char *str, ...)
{
  va_list args;
  va_start(args, str); // argsは２番目の引数を指すように設定
  printf(str, args);
  if (fp != NULL)
  {
    fprintf(fp, str, args); // ファイル出力
  }
  va_end(args);
}
