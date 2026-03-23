#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  // 構造体へのポインタ 🔗
  typedef struct
  {
    int x;
    int y;
  } Point;
  Point point;
  Point *p = &point;
  point.x = 10;
  point.y = 20;
  printf("%d %d \n", (*p).x, (*p).y);
  printf("%d %d \n", p->x, p->y); // シンタックスシュガー： アロー演算子（矢印演算子） (arrow operator)

  // 自己参照構造体 🔗
  // ある構造体のメンバに、自分自身と同じ型の構造体を含めたい場合は、ポインタを利用する
  struct Student_tag
  {
    char *name;
    int grade;
    int class;
    int score;
    struct Student_tag *next;
  };
  struct Student_tag student = {"Arai Seiichi", 1, 1, 100};
  student.next = &student; // 自分自身のメモリアドレスを保持させることも可能（このような構造体を自己参照構造体 (self referencing struct)という）

  // offsetof 🔗
  // offsetofマクロを使うと、構造体のメンバが、先頭からどれだけの距離のところにあるかが分かる
  // 同じ構造体に含まれているメンバを指すポインタ同士を、関係演算子で比較した場合、手前側（構造体定義内で先に宣言されているメンバ）にある方がメモリアドレスは先（小さい）に来ているが、メンバ間にはパディングがある
  struct Data_tag
  {
    int a;
    double b;
    char c[16];
  };
  struct Data_tag data = {10, 1.5, "abcde"};
  printf("%p\n", &data.a);
  printf("%p\n", &data.b);
  printf("%p\n", data.c);
  printf("%lu\n", offsetof(struct Data_tag, a)); // 0
  printf("%lu\n", offsetof(struct Data_tag, b)); // 8 (aは4byteなので、間に4バイト分パディングされている)
  printf("%lu\n", offsetof(struct Data_tag, c)); // 16

  // アラインメント 🔗
  // パディングが入る理由は、コンパイラがオブジェクトをメモリの都合の良い場所に配置するためで、これをアラインメント（境界調整）(alignment)と呼ぶ
  // ある倍数のメモリアドレスにオブジェクトを配置することで、メモリアクセスの効率が良くなる
  // 要求されるアラインメントの単位は、実行環境によって異なりますし、型ごとにも異なり得る
  // int型や double型などの基本的な型は、多くの場合、その型の大きさの倍数のアラインメントを要求する（int型が 4バイトなら 4 の倍数、double型が 8バイトなら 8 の倍数といった具合
  // アラインメントの要求を満たすための作業は、コンパイラが適切におこなうので、基本的には、任せていれば問題ない

  // パディングの調整 🔗
  // 構造体のパディングに関していえば、プログラマーの工夫によって調整する余地がある
  // アラインメントの要求が大きい方から並べるようにすると、メンバ間のパディングを削減
  // ex
  struct Data_tag_fixed
  {
    double d;   // 8の倍数のアラインメントを要求
    int b;      // 4の倍数のアラインメントを要求
    short e;    // 2の倍数のアラインメントを要求
    char c[20]; // 1の倍数のアラインメントを要求
    char a;     // 1の倍数のアラインメントを要求
  };

  // フレキシブル配列メンバ (flexible array member)  🔗
  // 構造体の末尾のメンバに限り可変長配列を宣言可能
  // ただし、フレキシブル配列メンバ以外のメンバが１個以上必要
  struct Data_tag_flexible
  {
    int value;
    int array[]; // 要素数を空にする(可変長配列)
  };
  struct Data_tag_flexible data_flexible1;
  printf("%zu\n", sizeof(data_flexible1.value)); // 4 メンバvalueのサイズ
  printf("%zu\n", sizeof(data_flexible1));       // 4 構造体全体のサイズ (メンバvalueのサイズと同じ)

  // 動的メモリ割り当てを利用することで可変長な配列が扱える
  const size_t size = 5;                                                                           // フレキシブル配列メンバのサイズ
  struct Data_tag_flexible *data_flexible2 = malloc(sizeof(struct Data_tag) + sizeof(int) * size); // sizeof(構造体全体) + sizeof(フレキシブル配列メンバの要素の型) * 要素数(フレキシブル配列メンバの要素数)
  data_flexible2->value = 0;
  for (size_t i = 0; i < size; ++i)
  {
    data_flexible2->array[i] = i;
  }
  for (size_t i = 0; i < size; ++i)
  {
    printf("%d\n", data_flexible2->array[i]);
  }
  free(data_flexible2);
}
