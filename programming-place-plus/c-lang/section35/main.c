#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  // 動的記憶域期間(dynamic storage duration) 🔗
  // 動的記憶域期間を持つオブジェクトは、プログラム実行中に、任意のタイミングでメモリ上に置かれ、任意のタイミングで削除できる
  // プログラムの実行中にメモリを確保することを、動的メモリ割り当て（ダイナミックメモリアロケーション） (dynamic memory allocation) と呼ぶ
  // また、使い終わったときにメモリを返却する過程を、メモリを解放（デアロケーション） (deallocation、free、release) すると表現する

  // malloc関数と free関数 🔗
  // void* malloc(size_t size);
  int *p1 = malloc(sizeof(int));         // int 1個分
  int *p2 = malloc(sizeof(int) * 100);   // int 100個分
  char *p3 = malloc(sizeof(char) * 101); // 100文字分(末尾のヌル文字(‘\0’) も格納できるだけの領域が必要)

  // void free(void* ptr);
  // 引数には、malloc関数が返したポインタを渡す
  // free関数で解放することを忘れても、OS がきちんと管理している多くの環境では、プログラム終了時に自動的に解放さるが、C言語は必ずしもそうではない
  int *p = malloc(sizeof(int));
  *p = 123;
  printf("%d\n", *p);
  free(p);

  // 動的メモリ割り当ては、実行速度の面でも、メモリ使用量の面でも不利
  // プログラムを実行してからでないと、どれだけの大きさのメモリがあれば十分なのか分からない場合につかう
  // ex) 下記のプログラムはデータの総件数がプログラム実行時点では不明なので、動的にメモリを確保するために、mallocが必要
  puts("データの件数を入力してください。");
  char buf[40];
  int data_num;
  fgets(buf, sizeof(buf), stdin);
  sscanf(buf, "%d", &data_num);

  int *data_array = malloc(sizeof(int) * data_num); // 動的メモリ確保
  if (data_array == NULL)
  {
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < data_num; ++i)
  {
    puts("データを入力してください。");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &data_array[i]);
  }
  for (int i = 0; i < data_num; ++i)
  {
    printf("%d: %d\n", i + 1, data_array[i]);
  }
  free(data_array);

  // calloc関数 🔗
  // void* calloc(size_t n, size_t size);
  // 配列の動的な確保
  // malloc関数と異なり、確保された領域の全ビットが自動的に 0 で埋められる
  // malloc関数で確保して、memset関数で 0 を埋めるのと同じ結果になる
  const int size = 10;
  int *array = calloc(size, sizeof(int));
  if (array == NULL)
  {
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < size; ++i)
  {
    printf("%d\n", array[i]);
  }
  free(array);

  // 注意事項のまとめ 🔗

  // ■ malloc関数、calloc関数に関して
  // 失敗して、ヌルポインタを返す可能性もある
  // malloc関数で確保されたメモリ領域は、不定な状態である
  // calloc関数で確保されたメモリ領域は、全ビットが 0 になっているが、これがすべての型にとって適切であるとは限らない
  // 文字列のための領域を確保する場合には、末尾の ‘\0’ の分を忘れないこと
  // 確保する大きさとして 0 を渡した場合の動作は定められていない
  // 使い終わったメモリ領域はそのままにせず、free関数で解放すること
  //
  // ■ free関数に関して、
  // 実引数は、malloc関数、calloc関数、realloc関数（次の項）のいずれかで確保された領域のメモリアドレスか、ヌルポインタでなければならない
  // 実引数にヌルポインタを渡しても、何も起こらないことが保証されている
  // 解放後のメモリ領域がどのような状態になるかは不定である
  // 解放済みのメモリ領域を再度解放する行為（二重解放）をしてはならない

  // realloc関数 🔗
  // 動的に確保した領域の大きさを、後から変更する関数
  // void *realloc(void *ptr, size_t size);
  // 1. malloc関数で、新しいメモリ領域を割り当てる
  // 2. memcpy関数で、古いメモリ領域にあったデータを、新しいメモリ領域へコピーする
  // 3. free関数で、古いメモリ領域を解放する
  // 4. 新しい領域のメモリアドレスを返す
  // ※ 新しく確保しなおしているため、メモリアドレスは変わっているので、古いポインタを使って間接参照を行ってはならない
  // ex) arrayの要素数を入力に応じてインクリメンタルに増やしている
  int *array1 = NULL;
  size_t size1 = 0;
  while (1)
  {
    char buf[40];
    int num;
    puts("次のデータを整数で入力してください。負数を入力すると終了します。");
    fgets(buf, sizeof(buf), stdin);
    sscanf(buf, "%d", &num);
    if (num < 0)
    {
      break;
    }
    size1++;
    // 領域を拡張する
    int *tmp = realloc(array1, sizeof(int) * size1);
    if (tmp == NULL)
    {
      // realloc関数が失敗した場合、元の領域は解放されずに残されている
      // 自分で free関数を呼び出して終了する
      free(array1);
      exit(EXIT_FAILURE);
    }
    array1 = tmp;
    tmp = NULL; // 安全策。確保された領域を指すポインタを array1 だけに限定する
    // 入力されたデータを格納
    array1[size1 - 1] = num;
  }
  // 結果を出力
  for (int i = 0; i < size1; ++i)
  {
    printf("%d\n", array1[i]);
  }
  free(array1);
}
