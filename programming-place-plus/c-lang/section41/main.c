#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static void put_file_line(FILE *fp);
int main(void)
{
  // ランダムアクセス 🔗
  // 先頭から順番に順序どおりに読み書きしていくようなアクセス方法のことを、シーケンシャルアクセス、順次アクセス (sequential access) と呼ぶ
  // 任意の位置に自由に移動しながら読み書きをおこなう方法を、ランダムアクセス、直接アクセス (random access) と呼ぶ
  FILE *fp1 = fopen("test.txt", "r");
  if (fp1 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  put_file_line(fp1);     // １行目
  long pos1 = ftell(fp1); // ファイルポジションを保存
  if (pos1 == -1L)
  {
    fputs("ファイルポジションの取得に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  put_file_line(fp1);                  // ２行目
  put_file_line(fp1);                  // ３行目
  if (fseek(fp1, pos1, SEEK_SET) != 0) // 保存しておいた位置へ復帰
  {
    fputs("ファイルポジションの移動に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  put_file_line(fp1);                // ２行目
  if (fseek(fp1, 0L, SEEK_SET) != 0) // 先頭へ移動
  {
    fputs("ファイルポジションの移動に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  put_file_line(fp1); // 1行目
  if (fclose(fp1) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }

  // fgetpos関数とfsetpos関数 🔗
  // fseek関数や ftell関数の引数や戻り値の型は long int型で、この最大値は 2,147,483,647 (≒2GB)
  // 巨大なファイルでシークを扱うには、fgetpos関数や fsetpos関数を利用する
  FILE *fp2 = fopen("test.txt", "r");
  if (fp2 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  fpos_t pos2;
  put_file_line(fp2);           // １行目
  if (fgetpos(fp2, &pos2) != 0) // ファイルポジションを保存
  {
    fputs("ファイルポジションの取得に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  put_file_line(fp2);           // ２行目
  put_file_line(fp2);           // ３行目
  if (fsetpos(fp2, &pos2) != 0) // 保存しておいた位置へ復帰
  {
    fputs("ファイルポジションの移動に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  put_file_line(fp2);                // ２行目
  if (fseek(fp1, 0L, SEEK_SET) != 0) // 先頭へ移動
  {
    fputs("ファイルポジションの移動に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  put_file_line(fp1); // 1行目
  if (fclose(fp2) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
}

static void put_file_line(FILE *fp)
{
  char buf[80];
  if (fgets(buf, sizeof(buf), fp) == NULL)
  {
    fputs("ファイルからの読み込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  char *p = strchr(buf, '\n'); // 末尾の改行文字を取り除く
  if (p != NULL)
  {
    *p = '\0';
  }
  puts(buf);
}
