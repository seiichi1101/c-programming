#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <locale.h>

#define STR1 "klmno"
#define STR2 "pqrst"

int main(int argc, char *argv[])
{
  // マルチバイト文字 🔗
  // ASCIIコードは、１文字を 7ビットの整数値で表現ｓるため「27 = 128」ですから、わずか 128通
  // 日本語のような文字列では足りないので、UTF-8やShift-JISがつかわれる
  // このような文字コードでは、１文字を表現するための大きさが一定ではないため、マルチバイト文字（多バイト文字） (multibyte character)　と呼ばれる

  // マルチバイト文字を扱う標準ライブラリ関数 🔗
  // 1文字が 1バイトでない文字を含んでいても、文字数をカウントできる方法
  // int mblen(const char* s, size_t n);
  // mblen関数自体はマルチバイト文字列の文字数を返すのではなく、あるマルチバイト文字が、何バイトで表現されるのかを返す

  const char str[] = "日本語を使うテスト";
  printf("strlen: %zu\n", strlen(str)); // 9文字なのに27とでる。(strlenは1文字1byteという前提で処理されるため、単にバイト数がでる)

  if (setlocale(LC_CTYPE, "") == NULL) // LC_CTYPE をネイティブロケールに変更
  {
    fputs("ロケールの設定に失敗しました。\n", stderr);
    return EXIT_FAILURE;
  }
  int i = 0;
  int char_count = 0;
  while (str[i] != '\0')
  {
    int res = mblen(&str[i], MB_CUR_MAX);
    if (res < 0)
    {
      fputs("不正な文字を含んでいます。\n", stderr);
      return EXIT_FAILURE;
    }

    i += res; // バイト分進む
    char_count++;
  }
  printf("length: %d\n", char_count);

  // 文字列リテラルの連結 🔗
  // 文字列リテラルを続けて記述すると、それぞれが連結して書かれたことになる
  char str1[] = "abcde"
                "fghij";
  char str2[] = STR1 STR2;
  puts(str1);
  puts(str2);
}
