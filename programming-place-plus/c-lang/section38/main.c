#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define SIZE_OF_ARRAY(array) (sizeof(array) / sizeof(array[0]))

void main_proc_for_easy(void)
{
  puts("簡単なモードで実行。");
}
void main_proc_for_normal(void)
{
  puts("標準的な難易度のモードで実行。");
}
void main_proc_for_hard(void)
{
  puts("難しいモードで実行。");
}
int compare_int(const void *a, const void *b);

int main(void)
{
  // 関数ポインタ (function pointer) 🔗
  // ポインタはメモリアドレスを持つものであれば、なんでも指し示せるため、関数もメモリア上にあるため、指し示すことは可能
  // 宣言: 戻り値の型 (*変数名) (仮引数の並び) = 関数名
  // 例: int (*func_ptr)(const char*) = func;
  typedef void (*main_proc_t)(void); // 関数ポインタ型
  // メイン処理の関数テーブル
  static const main_proc_t main_proc_array[] = {
      main_proc_for_easy,
      main_proc_for_normal,
      main_proc_for_hard,
  };
  // input
  puts("難易度を選んでください。");
  puts("0-2 で大きいほど難しくなります。");
  char str[40];
  int level;
  fgets(str, sizeof(str), stdin);
  sscanf(str, "%d", &level);
  // 難易度に応じたメインの処理を実行する
  main_proc_array[level](); // arrayに格納した関数ポインタを呼び出している（関数ポインタは特別なポインタであり、C言語の仕様上、関数ポインタに対して () を適用すると自動的にデリファレンスされて関数が実行されるため、*は不要）

  // qsort関数 🔗
  // void qsort(void* base, size_t count, size_t size, int (*compar)(const void* elem1, const void* elem2));
  // 標準ライブラリで関数ポインタを利用した例
  int table[] = {66, 85, 70, 92, 61, 89};
  qsort(table, SIZE_OF_ARRAY(table), sizeof(int), compare_int); // 比較処理を関数ポインタで渡すような仕様になっている
  for (size_t i = 0; i < SIZE_OF_ARRAY(table); i++)
  {
    printf("%d\n", table[i]);
  }

  // bsearch関数 🔗
  // void* bsearch(const void* key, void* base, size_t count, size_t size, int (*compar)(const void* key, const void* value));
  // 標準ライブラリで関数ポインタを利用した例
  puts("サーチする値を入力してください。");
  char str1[40];
  int target;
  fgets(str1, sizeof(str1), stdin);
  sscanf(str1, "%d", &target);
  // サーチ
  int *search_result = bsearch(&target, table, SIZE_OF_ARRAY(table), sizeof(int), compare_int);
  if (search_result == NULL)
  {
    printf("存在しません。\n");
  }
  else
  {
    printf("発見しました。\n");
  }
}

int compare_int(const void *a, const void *b) // void *a は型を持たない汎用ポインタ
{
  int a_num = *(const int *)a; // キャスト
  int b_num = *(const int *)b;
  if (a_num < b_num)
  {
    return -1;
  }
  else if (a_num > b_num)
  {
    return 1;
  }
  return 0;
}
