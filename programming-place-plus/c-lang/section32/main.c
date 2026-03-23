#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define SIZE_OF_ARRAY(array) (sizeof(array) / sizeof(array[0]))

int main(void)
{
  // アドレス計算 🔗
  int array[] = {0, 10, 20, 30, 40};
  for (int i = 0; i < SIZE_OF_ARRAY(array); ++i)
  {
    printf("%d: %p\n", i, &array[i]); // arrayなので、4(byte)ずつ増えたメモリアドレスが表示される
  }

  // ポインタのインクリメント/デクリメント
  for (int *p = &array[0]; p != &array[SIZE_OF_ARRAY(array)]; p++)
  {
    printf("%d\n", *p); // インクリメント操作では、メモリアドレスが +1 されるのではなく、sizeof(指し示す先の型) 分だけ加算される
  }

  // 配列とポインタの関係性 🔗
  // 「配列とポインタはまったく異なるもの」
  // どちらでも同じように動作する場面があるため混乱している人もいるようですが、明確に異なるものであるという認識をもつことが大切
  int *p = &array[0];
  for (int i = 0; i < SIZE_OF_ARRAY(array); ++i)
  {
    // 下記の２つは同じ様に動作するが、「配列=ポインタ」という訳ではない
    // 式の中で array のような配列が現れたときは、暗黙的に、その配列の先頭を指すポインタに置き換わる」だけ
    printf("%d\n", array[i]);
    printf("%d\n", p[i]);
  }
  p = array; // p = &array[0] と同じ。つまりarrayの先頭のポインタを代入している

  // 文字列 🔗
  // 文字列リテラルの正体は char型のarray
  // 下記は同じ動作に見えるが、実際は違う
  char str1[] = "abcde"; // char arrayに"abcde"を代入している
  char *str2 = "abcde";  // 既にメモリ上のどこかに存在してる"abcde"文字列リテラル（Rustの静的領域というスタックでもヒープでもない領域に格納されるやつ）のポインタの先頭を代入している
  printf("%s\n", str1);
  printf("%s\n", str2);

  // const型修飾子 🔗
  // 文字列リテラルを書き換えようとする行為は、未定義の動作（Cの標準仕様に規定されておらず、処理系によって動作が異なるやつ）
  // "abcde"[2] = 'x'; // コンパイルできるが、未定義動作

  // constによる制御
  int num = 100;
  int *const p1 = &num; // p が保持する「メモリアドレス」を変更できない
  *p1 = 200;            // OK
  // p1 = NULL;            // コンパイルエラー
  int num2 = 200;
  const int *p2 = &num; // p が指し示す先にある「実体」を変更できない
  p2 = &num2;           // OK
  // *p2 = 0;              // コンパイルエラー
  const int *const p3 = &num; // p が保持するメモリアドレスも、指し示す先にある「実体」も変更できない
  // *p3 = 200;                  // コンパイルエラー
  // p3 = NULL;                  // コンパイルエラー

  // 配列とポインタの実用上の違い 🔗
  // strcmp関数を使えば文字列の内容を比較可能
  char *strp1 = "abcde";

  if (strp1 == "abcde")
  {
    puts("==演算子による比較（未保証）"); // メモリ上の同じものを指すようにコンパイルされていれば if文は真になるが、保証がない。あくまでポインタアドレスを比較している
  }
  if (strcmp(strp1, "abcde") == 0)
  {
    puts("strcmp関数による比較");
  }

  // 文字列の長さ 🔗
  char str[] = "abcde";
  char *strp2 = "abcde";
  // 配列として宣言された文字列変数であれば、sizeof演算子を利用可能
  printf("%zu\n", sizeof(str) - 1); // 文字列は、末尾の ‘\0’ の分まで確保されているので、sizeof演算子の返す値から -1 する

  // 文字数を知るための汎用的な手段は、strlen関数を使うこと
  //    strlen関数は、実引数で指定した文字列の文字数を、size_t型で返す
  //    strlen関数は、 ‘\0’ までの文字数をカウントして返します。
  printf("%zu\n", strlen(str));
  printf("%zu\n", strlen(strp2));
  printf("%zu\n", strlen("abc\0de"));

  // 複合リテラル 🔗
  // 複合リテラルを関数内で使った場合、生成されたオブジェクトは、記述した位置を囲むブロック内でだけ有効であり、自動記憶域期間（第２２章）をもちます。
  // 一方、関数の外側で使った場合は、静的記憶域期間（第２２章）をもちます。
  // 複合リテラルによって生成されたオブジェクトは配列型ですから、その値を代入する際には、ポインタ型に変換されます。
  // そのため、変数に受け取るのならポインタ型で受け取らなければなりません。
  int *pa;
  pa = (int[]){0, 1, 2, 3}; // 「無名の一時的な配列を作り、そのアドレスを ポインタ型pa に代入」 という処理
  for (int i = 0; i < 4; ++i)
  {
    printf("%d\n", pa[i]);
  }
}
