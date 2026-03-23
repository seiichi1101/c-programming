#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

long get_file_size(FILE *fp);

int main(void)
{
  // バイナリファイル 🔗
  // 文字だけで構成されてたファイルをテキストファイルび、0 と 1 のビットの並びで表現されたファイルを、バイナリファイルと呼ぶ
  // テキストファイルは「文字データ」として扱われ、utf-8やasciiなどの**エンコーディング**に基づいて解釈されるファイルを指す
  // バイナリファイルは「任意のバイト列」として扱われ、特定の**フォーマット**（画像、動画、音声、圧縮ファイルなど様々）を持つことが多い
  // エンコーディングは「文字をバイト列として表現するルール」、フォーマットは「データの構造や規則を定めたもの」
  // また両者には、改行の違いがある
  //    テキストファイルとして読み書きをおこなう場合、改行文字を本当に “改行” の意味で扱いますが、バイナリファイルの場合は単なるビットの並びでしかない

  // エンディアン 🔗
  // エンディアン（=バイトオーダー (byte order)）は、2バイト以上あるデータをメモリ上に配置するとき、各バイトをどのように並べるのかというルールのこと
  // ex) 900(10進数) = 0x384(16進数)
  //    バイトの整数(int)として書き出したものなので、「0x00 0x00 0x03 0x84」の４つのバイトにわけられる
  //    ビッグエンディアン方式: 元の順番「0x00 0x00 0x03 0x84」
  //    リトルエンディアン方式: 逆の順番「0x84 0x03 0x00 0x00」
  //      Intel系はリトルエンディアン

  // 文字コード 🔗
  // hexdump(16進数)の2文字は 16*16 = (2^4)*(2^4) = 2^8 = 8bit = 1Byte
  // Asciiエンコードした文字列 x, y, z はhexdumpでそれぞれ、78, 79, 7A となる
  printf("%X,%X,%X\n", 'x', 'y', 'z'); // フォーマット指定子 %X は、整数を 大文字の 16 進数 で表示するためのフォーマット

  // fwrite関数による書き込み 🔗
  // size_t fwrite(const void* restrict ptr, size_t size, size_t n, FILE* restrict stream);
  FILE *fp1 = fopen("test.bin", "wb");
  if (fp1 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  int num1 = 900;
  double d1 = 7.85;
  char str1[] = "xyzxyz";
  if (fwrite(&num1, sizeof(num1), 1, fp1) < 1)
  {
    fputs("ファイルへの書き込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fwrite(&d1, sizeof(d1), 1, fp1) < 1)
  {
    fputs("ファイルへの書き込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fwrite(str1, sizeof(str1[0]), sizeof(str1), fp1) < sizeof(str1))
  {
    fputs("ファイルへの書き込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fclose(fp1) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }

  // fread関数による読み込み 🔗
  // size_t fread(void* restrict ptr, size_t size, size_t n, FILE* restrict stream);
  FILE *fp2 = fopen("test.bin", "rb");
  if (fp2 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  // 事前に型を決めている点に注目
  // バイナリファイルの読み込みは、その中身のフォーマットが正確に分かっていないと、正しく扱うことができない
  // つまりフォーマットが決められている前提で書き込みと、読み込みの処理をしていることになる
  int num2;
  char str2[7];
  double d2;
  if (fread(&num2, sizeof(num2), 1, fp2) < 1)
  {
    fputs("読み込み中にエラーが発生しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fread(&d2, sizeof(d2), 1, fp2) < 1)
  {
    fputs("読み込み中にエラーが発生しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fread(str2, sizeof(str2[0]), sizeof(str2), fp2) < sizeof(str2))
  {
    fputs("読み込み中にエラーが発生しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  printf("%d\n", num2);
  printf("%lf\n", d2);
  printf("%s\n", str2);
  if (fclose(fp2) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }

  // ランダムアクセス 🔗
  // テキストファイルと比べると、バイナリファイルの場合は自由度が高い
  //  fseek関数の使用時には、第２引数の移動量のところに自由に値を指定でき、１バイト単位でファイルポジションを移動可能
  FILE *fp3 = fopen("test.bin", "rb");
  if (fp3 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  printf("%ld\n", get_file_size(fp3));
  if (fclose(fp3) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }

  // 改行文字 🔗
  // c言語上改行は \n だが、これはテキストファイルとして書き込む際は、OSなどの環境によって変換される
  // 例えば、下記のコードではtest.txtはテキストファイルとして出力されている
  // そのため、テキストエディタで表示すれば適切に改行されているが、バイナリエディタやhexdumpでみるとASCII文字コードのCR（復帰、0D(16進)）、LF（改行、0A(16進)）などが入っているのが分かる
  // CR+LF になるか、 LF だけかは、その環境に依存するので、windowsで書きだしたデータをmacで読もうとするとゴミ(CR)が入っているということがある
  FILE *fp4 = fopen("test4.txt", "w");
  if (fp4 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fputs("xyz\nxyz", fp4) == EOF) // 改行文字を含んだ文字列を書き込む
  {
    fputs("ファイルへの書き込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fclose(fp4) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  // 改行を含む文字列をバイナリファイルとして保存する場合は、テキストファイルの様に改行コードを環境によって変換されることはない
  // バイナリエディタやhexdumpでみるとASCII文字コードでLF（改行、0A(16進)）のみが入る
  // 単にASCIIのコードポイントで表現すると '0A' となる１バイトデータが入っているにすぎない
  char str[] = "xyz\nxyz";
  FILE *fp5 = fopen("test5.bin", "wb");
  if (fp5 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fwrite(str, sizeof(str[0]), sizeof(str), fp5) < sizeof(str))
  {
    fputs("ファイルへの書き込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fclose(fp5) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
}

// ファイルのサイズを取得
// ftellが返す値は、ファイルの先頭からのバイト数なので、このサイズがそのままファイルサイズ（バイト）と一致する
long get_file_size(FILE *fp)
{
  long fpos_save = ftell(fp); // 現在のファイルポジションを保存
  if (fpos_save == -1L)
  {
    fputs("ファイルポジションの取得に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fseek(fp, 0, SEEK_END) != 0) // ファイルの末尾まで移動して、その位置を調べる
  {
    fputs("ファイルポジションの移動に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  long size = ftell(fp);
  if (size == -1L)
  {
    fputs("ファイルポジションの取得に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fseek(fp, fpos_save, SEEK_SET) != 0) // ファイルポジションを元に戻す
  {
    fputs("ファイルポジションの移動に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  return size;
}
