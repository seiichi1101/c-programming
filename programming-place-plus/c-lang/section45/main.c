#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// 引数のある main関数 🔗
int main(int argc, char *argv[])
{
  if (argc < 3)
  {
    fputs("コマンドライン引数が不足しています。\n", stderr);
    exit(EXIT_FAILURE);
  }

  // int target_line = atoi(argv[2]); // AsciiをIntに変換する関数atoi(Ascii To Integer)。※ただ、intに変換できない値を渡してもエラーにならない
  char *end_ptr;
  errno = 0;
  int target_line = strtol(argv[2], &end_ptr, 10); // 第２引数は最初の変換不能な部分のメモリアドレス受け取るポインタ変数、第３引数は基数（N進数）
  if (errno == ERANGE || argv[2] == end_ptr)       // strtolであればエラー判定可能
  {
    fprintf(stderr, "行数の指定が無効です。(%s)\n", argv[2]);
    exit(EXIT_FAILURE);
  }

  FILE *fp = fopen(argv[1], "r"); // 第１引数で指定したファイルを読み込み
  if (fp == NULL)
  {
    fprintf(stderr, "%s のオープンに失敗しました。\n", argv[1]);
    exit(EXIT_FAILURE);
  }
  for (int line = 1;; ++line)
  {
    char buf[80];
    if (fgets(buf, sizeof(buf), fp) == NULL)
    {
      if (feof(fp))
      {
        break;
      }
      else
      {
        fputs("ファイルの読み取りに失敗しました。\n", stderr);
        exit(EXIT_FAILURE);
      }
    }
    if (line != target_line) // 第２引数で指定した行以外はスキップ
    {
      continue;
    }
    char *p = strchr(buf, '\n'); // 末尾の改行文字を取り除く
    if (p != NULL)
    {
      *p = '\0';
    }
    puts(buf);
  }
  if (fclose(fp) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
}
