#include <stdio.h>
#include <stdarg.h>
#include <assert.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
  // ビットフィールド 🔗
  // 構造体や共用体のメンバが使用するメモリの大きさを、ビット単位で指定可能
  // このような指定が行われたメンバを、ビットフィールド(bit - field)と呼ぶ

  struct Data1
  {
    signed int a : 15;
    signed int b : 20;
    signed int c : 15;
    signed int d : 10;
  };
  // 記憶領域の単位（アラインメント）がintの4byte(32bit)なので、メモリ配置は`| (a:15bit,余り:16bit) | (b:20bit,余り:12bit) | (c:15bit,d:10bit,余り:7bit) |`となる
  printf("%zu\n", sizeof(struct Data1)); // 4byte * 3 = 12byte (96bit)

  struct Data2
  {
    signed int a : 15;
    signed int c : 15;
    signed int b : 20;
    signed int d : 10;
  };
  // メモリ配置は`| (a:15bit,c:15bit,余り:2bit) | (b:20bit,d:10bit,余り:2bit)` となる
  printf("%zu\n", sizeof(struct Data2)); // 4byte * 2 = 8byte (64bit)

  // 0 ビットの指定 🔗
  // 名前のないビットフィールドでは、ビット数の指定を 0 できる
  // 前のビットフィールドが使いきらなかった、記憶域単位の残りを使わないことを意味する
  struct Data3
  {
    signed int a : 15;
    signed int : 0;    // 余った領域は使わせない (名前のないビットフィールド (unnamed bit-field))
    signed int b : 10; // 新しい記憶域単位を使う
    signed int c : 20;
    signed int d : 10;
  };
  // メモリ配置は`| (a:15bit,unnamed bit-filed:17bit) | (b:10bit,c:20bit,余り:2bit) | (b:10bit,余り:22bit) |` となる
  printf("%zu\n", sizeof(struct Data3)); // 4byte * 3 = 12byte (96bit)

  // ビットフィールドの使い方 🔗
  // ビットフィールドは、メモリアドレスを取得できないこに注意が必要
  // モリアドレスはバイト単位で割り振られているものなので、中途半端なビット位置に値を格納している可能性があるビットフィールドでは、メモリアドレスを表現できないことがあるから
  // 使いどころ
  //  メモリが非常に少ない環境では、この用途でビットフィールドを使うことに価値があるかもしれません。
  //  しかし、メモリが十分に豊富な環境では、節約の意味がほとんど無いうえに、処理速度も低下する恐れがあるため、ほとんど価値がありません。
  struct Data4
  {
    signed int a : 5;
    unsigned int b : 3;
    int c;
  };
  struct Data4 data = {15, 7, 100};
#if 0
    int* pb = &data.b;  // コンパイルエラー
#endif
  int *pc = &data.c;
  printf("%d %u %d\n", data.a, data.b, data.c);
}
