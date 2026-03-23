#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  // ファイルへの出力 🔗
  // FILE* fopen(const char* restrict filename, const char* restrict mode);
  // fopen関数によってストリームに結びついたファイルは、必要な情報を入れた FILE という型のオブジェクトを使って操作する
  FILE *fp1 = fopen("hello.txt", "w");
  fputs("Hello, World\n", fp1);
  fclose(fp1);

  // ファイルからの入力 🔗
  FILE *fp2 = fopen("hello.txt", "r");
  char buf[40];
  fgets(buf, sizeof(buf), fp2);
  puts(buf);
  fclose(fp2);

  // エラーの確認 🔗
  FILE *fp3 = fopen("hello.txt", "w");
  if (fp3 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fputs("Hello, World\n", fp3) == EOF)
  {
    fputs("ファイルへの書き込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fclose(fp3) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
}
