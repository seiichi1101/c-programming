#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main(void)
{
  // ファイルの削除 🔗;
  // int remove(const char *filename);
  // 指定したファイルがどこかからアクセスされている場合、remove関数がどういう結果になるかは、処理系定義による

  // ファイル名の変更 🔗
  // int rename(const char* old, const char* new);
  // 新しい名前をもったファイルがすでに存在していた場合の動作は、処理系定義による

  // ファイルの移動 🔗
  // ファイル名の変更で利用した、rename関数の第２に引数に、移動先のディレクトリ名を含めれば、移動可能

  // ファイルのコピー 🔗
  // ファイルのコピーを簡単に行える標準ライブラリ関数はない
  // ファイルを読み取り用にオープンし、書き込み用にオープンされた別のファイルへ１文字ずつ複写するしかない
  // どんな種類のファイルであってもコピーできるようにするためには、バイナリモードで扱うことが必要
  // テキストモードで読み込むと、偶然含まれていた改行文字と同じ値のバイトが、勝手に変換されてしまう可能性がある
  const char *error_msg = "";
  FILE *fp_src = fopen("test.txt", "rb");
  if (fp_src == NULL)
  {
    error_msg = "コピー元のファイルオープンに失敗しました。";
    goto error;
  }
  FILE *fp_dest = fopen("test_copy.txt", "wb");
  if (fp_dest == NULL)
  {
    error_msg = "コピー先のファイルオープンに失敗しました。";
    goto error;
  }
  // バイナリデータとして 1バイトずつ読み込み、1バイトずつ書き込む
  while (1)
  {
    char c;
    if (fread(&c, sizeof(c), 1, fp_src) < 1)
    {
      if (feof(fp_src))
      {
        break;
      }
      else
      {
        error_msg = "読み取り中にエラーが発生しました。";
        goto error;
      }
    }
    if (fwrite(&c, sizeof(c), 1, fp_dest) < 1)
    {
      error_msg = "書き込み中にエラーが発生しました。";
      goto error;
    }
  }
  if (fclose(fp_dest) == EOF)
  {
    error_msg = "コピー先のファイルクローズに失敗しました。";
    goto error;
  }
  if (fclose(fp_src) == EOF)
  {
    error_msg = "コピー元のファイルクローズに失敗しました。";
    goto error;
  }

  // ファイルの存在を調べる 🔗
  FILE *fp1 = fopen("test.txt", "r");
  if (fp1 == NULL)
  {
    puts("存在しない。");
  }
  else
  {
    puts("存在する。");
    fclose(fp1); // 忘れずにクローズすること
  }

  // system関数の利用 🔗
  // Ｃ言語の標準ライブラリ関数だけでは不可能なことでも、実行環境の助けを借りればできることもある
  // 標準ライブラリ関数の system関数を使うと、コマンドプロセッサへコマンド文字列を渡して、処理を行わせることができる
  // コマンドプロセッサ (command processor) とは、コンソールアプリケーションを実行するプログラムのこと
  system("cp test_copy.txt test_copy_copy.txt"); // system関数を使って、ターミナル (terminal) へ文字列を渡して、実行させることが可能

error:
  fprintf(stderr, "%s\n", error_msg);
  exit(EXIT_FAILURE);
}
