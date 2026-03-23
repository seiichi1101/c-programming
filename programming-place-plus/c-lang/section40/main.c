#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct Data_tag
{
  char text[32];
  int value;
};

static bool write_file1(FILE *fp, const char *text);
static bool read_file_and_puts1(FILE *fp);
static bool write_file2(FILE *fp, const struct Data_tag *data, size_t size);
static bool read_file_and_puts2(FILE *fp);

int main(void)
{
  // ファイルポジション 🔗
  // 読み書きの対象がファイル内のどの部分（どの位置）なのかという情報をファイルポジション (file position) と呼び、FILEオブジェクトの中で管理されている
  // ファイルポジションは、読み書きをおこなうたびに移動する
  // ファイルポジションを意図した場所に移動する方法の一つに、fseek関数がある
  // int fseek(FILE* stream, long int offset, int origin);
  FILE *fp1 = fopen("hello.txt", "w+"); // ファイルを読み書き両用でオープン
  if (fp1 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fputs("Hello, World\n", fp1) == EOF) // ファイルへ書き出す
  {
    fputs("ファイルへの書き込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fseek(fp1, 0L, SEEK_SET) != 0) // ファイルポジションを先頭に戻す
  {
    fputs("ファイルポジションの移動に失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  char buf1[80];
  if (fgets(buf1, sizeof(buf1), fp1) == NULL) // ファイルから読み込む
  {
    fputs("ファイルからの読み込みに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fclose(fp1) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  puts(buf1); // 読み込んだ文字列を、標準出力へ出力

  // ファイルの終わりの検出 🔗
  // fgets関数は、エラーの場合も、EOFの場合もNULLを返すので、判定が必要
  // ファイルの終わりに達したかどうかを判定するには、feof関数を使う
  FILE *fp2 = fopen("test.txt", "r");
  char buf2[80];
  if (fgets(buf2, sizeof(buf2), fp2) == NULL)
  {
    // feof関数を呼び出して、ファイルの終わりかどうか問い合わせる。
    // 戻り値が 0以外ならファイルの終わり、そうでなければエラー発生。
    if (feof(fp2))
    {
      printf("ファイルの終わりに到達しました \n");
    }
    else
    {
      fputs("エラーが発生しました。\n", stderr);
      exit(EXIT_FAILURE);
    }
  }

  // fgets関数が読み込む改行文字を取り除く 🔗
  // strchr関数をつかって安全に改行を取り除く
  // char* strchr(const char* s, int c);
  char buf3[80];
  if (fgets(buf3, sizeof(buf3), fp2) != NULL)
  {
    char *p = strchr(buf3, '\n'); // buf3の先頭から\nを探してポインタを返す
    if (p != NULL)
    {
      *p = '\0'; // 改行文字であれば、'\0' で上書きする
    }
  }

  // fputc関数と fgetc関数 🔗
  // １文字ずつの読み書き
  FILE *fp4 = fopen("hello.txt", "w+");
  if (fp4 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (!write_file1(fp4, "Hello, World"))
  {
    fputs("書き込み中にエラーが発生しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (!read_file_and_puts1(fp4))
  {
    fputs("読み込み中にエラーが発生しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fclose(fp4) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }

  // fprintf関数と fscanf関数 🔗
  // printf関数や、scanf関数に、ストリームの指定が加わった、fprintf関数、fscanf関数
  const struct Data_tag data[] = {
      "abc", 10,
      "defg", 20,
      "hijkl", 30};
  FILE *fp5 = fopen("test.txt", "w+");
  if (fp5 == NULL)
  {
    fputs("ファイルオープンに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (!write_file2(fp5, data, sizeof(data) / sizeof(data[0])))
  {
    fputs("書き込み中にエラーが発生しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (!read_file_and_puts2(fp5))
  {
    fputs("読み込み中にエラーが発生しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
  if (fclose(fp5) == EOF)
  {
    fputs("ファイルクローズに失敗しました。\n", stderr);
    exit(EXIT_FAILURE);
  }
}

static bool write_file1(FILE *fp, const char *text)
{
  for (const char *p = text; *p != '\0'; ++p) // １文字ずつ書き込む
  {
    fputc(*p, fp);
  }
  return !ferror(fp); // エラーの有無を返す
}
static bool read_file_and_puts1(FILE *fp)
{
  if (fseek(fp, 0L, SEEK_SET) != 0) // ファイルポジションを先頭に巻き戻す
  {
    return false;
  }
  bool ret = false;
  for (;;)
  {
    int c = fgetc(fp); // fgetc関数を呼び出して、１文字読み取る。
    if (c == EOF)      // EOF が返されたら、ファイルの終わりかエラー発生。
    {
      if (feof(fp)) // ファイルの終わりかどうかをチェック
      {
        ret = true;
        break;
      }
      else if (ferror(fp)) // エラー発生かどうかをチェック
      {
        ret = false;
        break;
      }
      else // EOF と同じ値の文字を読み取っているだけなので、そのまま続行
      {
      }
    }
    printf("%c", (char)c);
  }
  printf("\n");
  return ret;
}

static bool write_file2(FILE *fp, const struct Data_tag *data, size_t size)
{
  for (size_t i = 0; i < size; ++i)
  {
    if (fprintf(fp, "%s %d\n", data[i].text, data[i].value) < 0) // %sや%dを使い、変換指定が出来る
    {
      return false;
    }
  }
  return true;
}

static bool read_file_and_puts2(FILE *fp)
{
  if (fseek(fp, 0L, SEEK_SET) != 0)
  {
    return false;
  }
  for (;;)
  {
    struct Data_tag data;

    if (fscanf(fp, "%31s %d", data.text, &data.value) == EOF) // 最大31文字の単語を読み取るフォーマット指定 で、終端の \0 を含めるためには 配列サイズを32以上にする必要がある。
    {
      if (feof(fp))
      {
        return true;
      }
      else
      {
        return false;
      }
    }
    printf("%s %d\n", data.text, data.value);
  }
}
