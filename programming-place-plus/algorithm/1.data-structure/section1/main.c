// https: // programming-place.net/ppp/contents/algorithm/data_struct/001.html
#include <stdio.h>

#define SIZE_OF_ARRAY(array) (sizeof(array) / sizeof(array[0]))

void main()
{
  // 配列とは 🔗
  int array1[5];                  // 要素数 5 の配列. 要素は不定
  int array2[] = {0, 1, 2, 3, 4}; // 0,1,2,3,4 という要素を持つ配列. 要素数は自動判断により 5
  int array[] = {0, 1, 2, 3, 4};

  // 要素の参照 🔗
  // 配列のすべての要素の値を出力する
  for (size_t i = 0; i < SIZE_OF_ARRAY(array); ++i)
  {
    printf("%d\n", array[i]);
  }
  // 要素の追加 🔗
  // 末尾への追加
  int size = SIZE_OF_ARRAY(array);
  array[size++] = 999;
  for (size_t i = 0; i < size; ++i)
  {
    printf("%d\n", array[i]);
  }
}
