#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_NAME_LEN 32
#define ARRAY_SIZE 5

typedef struct
{
  char name[STUDENT_NAME_LEN];
  int grade;
  int class;
  int score;
} Student;

void print_student_data(const Student *student);
void print_array(int array[ARRAY_SIZE]);
void swap(int *a, int *b);
void get_col_and_row(int *col, int *row);

int main(void)
{
  // 関数に大きなデータを渡す 🔗
  // 配列はそのまま関数に受け渡せない(ポインタ渡しに変換される)が、構造体変数は代入操作が可能
  // ただ、データが大きいと処理時間を浪費するため、構造体を関数に渡す場合は、ポインタとして渡すという方法が使える
  const Student student = {"Seiichi Arai", 2, 3, 80};
  print_student_data(&student); // ポインタ渡し

  // 配列はポインタ渡しに変換される
  int array[ARRAY_SIZE] = {0, 1, 2, 3, 4};
  print_array(array);
  printf("%p\n", array); // print_arrayに渡して出力されるポインタアドレスと同じになる

  // 仮引数の配列に対する修飾子 🔗
  // 例）void func(int array[修飾子 10]);
  // 「修飾子」の部分に使用できるのは、const、restrict（第５７章）、volatile、static の４つのいずれか、あるいはこれらの組み合わせ
  // 1. const 配列の要素が変更されないことを保証する。
  // 2. restrict 配列ポインタが他のポインタとエイリアス（同じメモリ領域を指すこと）しないことを保証する。
  // 3. volatile 配列の要素が外部要因で変更される可能性があることを示す（ハードウェアレジスタなど）。
  // 4. static 可変長配列（VLA）を除き、仮引数の配列の長さが 指定されたサイズ以上である ことを保証する。

  // 関数に値を書き換えてもらう 🔗
  int num1 = 1;
  int num2 = 2;
  swap(&num1, &num2);
  printf("%d, %d\n", num1, num2);

  // 戻り値が複数欲しいとき 🔗
  // Ｃ言語の関数では、戻り値は 0個（void）か、1個のいずれか
  // ポインタを利用して、引数を経由して結果を返してもらう方法がある
  int col, row;
  get_col_and_row(&col, &row);
  printf("%d, %d\n", col, row);
}

void print_student_data(const Student *student) // constを付けらえる場所では積極的につける
{
  printf("name %s\n", student->name); // -> はアロー関数
  printf("grade %d\n", student->grade);
  printf("class %d\n", student->class);
  printf("score %d\n", student->score);
}

void print_array(int array[ARRAY_SIZE])
{
  for (int i = 0; i < ARRAY_SIZE; i++)
  {
    printf("%d", array[i]);
  }
  printf("\n");
  printf("%p\n", array);
}

void swap(int *a, int *b)
{
  assert(a != NULL && b != NULL);
  int tmp = *a;
  *a = *b;
  *b = tmp;
}

void get_col_and_row(int *col, int *row)
{
  *col = 1;
  *row = 2;
}
