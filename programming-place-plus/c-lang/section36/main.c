#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define SIZE_OF_ARRAY(array) (sizeof(array) / sizeof(array[0]))
#define ARRAY_COL_NUM 6 // 配列の列の数
#define ARRAY_ROW_NUM 5 // 配列の行の数

void print_message(const char **messages, size_t max);

int main(void)
{
  // ポインタへのポインタ(pointer to pointer) 🔗
  // int** 変数名;
  int num = 100;
  int *p = &num;
  int **pp = &p; // ポインタ変数p を指すポインタへのポインタ

  // 多重間接参照(multiple indirection)  🔗
  printf("%p\n", pp);   // pp が保持しているメモリアドレス（p のメモリアドレス）
  printf("%p\n", *pp);  // pp が指し示す先にある p が保持しているメモリアドレス（num のメモリアドレス）
  printf("%d\n", **pp); // pp が指し示す先にある p がさらに指し示す先にある値 (num の値)

  // 文字列へのポインタ 🔗
  // 式の中で配列が現れたとき、暗黙的にポインタに変換される（第３２章
  // ポインタへのポインタのよくある例
  const char *messages[] = {// この場合、const char*[5] なら const char**に内部的に変換される
                            "OK!",
                            "Error!",
                            "Hello, World!",
                            "Thank you!",
                            "Good Bye!"};
  print_message(messages, SIZE_OF_ARRAY(messages));

  // 多次元配列 🔗
  int array[][6] = {// 一番左の配列の要素数はコンパイラに判断させることができる
                    {0, 1, 2, 3, 4, 5},
                    {0, 1, 2, 3, 4, 5},
                    {0, 1, 2, 3, 4, 5},
                    {0, 1, 2, 3, 4, 5},
                    {0, 1, 2, 3, 4, 5}};
  for (int i = 0; i < 5; ++i)
  {
    for (int j = 0; j < 6; ++j)
    {
      printf("%p ", &array[i][j]);
    }
    printf("\n");
  }

  // 動的な二次元配列 🔗

  // 1) ２次元配列を動的メモリ確保
  int **array1 = calloc(ARRAY_ROW_NUM, sizeof(int *)); // 確保しようとするメモリはintのポインタ型 (int*) のためのものでるので、**int型である必要がある
  for (int i = 0; i < ARRAY_ROW_NUM; ++i)
  {
    array1[i] = calloc(ARRAY_COL_NUM, sizeof(int));
  }
  for (int i = 0; i < ARRAY_ROW_NUM; ++i)
  {
    for (int j = 0; j < ARRAY_COL_NUM; ++j)
    {
      printf("%d ", array1[i][j]); // 二次元配列の要素を出力
    }
    printf("\n");
  }
  for (int i = 0; i < ARRAY_ROW_NUM; ++i)
  {
    free(array1[i]); // メモリ解放
  }
  free(array1);

  // 2) 疑似２次元配列を動的メモリ確保
  int *array2 = calloc(ARRAY_ROW_NUM * ARRAY_COL_NUM, sizeof(int)); // 行と列をまとめた一次元配列を動的に確保
  for (int i = 0; i < ARRAY_ROW_NUM; ++i)
  {
    for (int j = 0; j < ARRAY_COL_NUM; ++j)
    {
      printf("%d ", array2[i * ARRAY_COL_NUM + j]); // 一次元配列の要素を出力
    }
    printf("\n");
  }
  free(array2); // メモリ解放
}

void print_message(const char **messages, size_t max) // 第一引数は、 const char*[5]と同等
{
  for (size_t i = 0; i < max; ++i)
  {
    puts(messages[i]);
  }
}
