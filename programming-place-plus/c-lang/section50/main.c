#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#define SIZE_OF_ARRAY(array) (sizeof(array) / sizeof(array[0]))
#define STATIC_ASSERT(exp) typedef char static_assert_dummy[exp ? 1 : -1]
#define COLOR_NUM (5) // 色の総数

// 色の列挙型
enum Color_tag
{
  RED,
  GREEN,
  BLUE,
  WHITE,
  BLACK
};

// 色の日本語表記
static const wchar_t *const COLOR_NAME_TABLE[COLOR_NUM] = {
    L"赤",
    L"緑",
    L"青",
    L"白",
    L"黒"};

/*
コンパイル時のアサートを追加することで、より堅牢なコードに改善可能

ここでコンパイルエラーになったら、列挙型Color_tag の列挙子の個数と、
配列の要素数が一致していない。
*/

STATIC_ASSERT(SIZE_OF_ARRAY(COLOR_NAME_TABLE) == COLOR_NUM);

int main()
{
  // 列挙型 🔗
  // 列挙型名を使うときには「enum タグ名」のように記述する
  enum BloodType_tag
  {
    BLOOD_TYPE_A,  // 0
    BLOOD_TYPE_B,  // 1
    BLOOD_TYPE_AB, // 2
    BLOOD_TYPE_O,  // 3
  };

  // 基本的な使い方 🔗
  if (setlocale(LC_CTYPE, "") == NULL) // 日本語を利用するため、LC_CTYPE をネイティブロケールに変更
  {
    fputs("ロケールの設定に失敗しました。\n", stderr);
    return EXIT_FAILURE;
  }

  enum Color_tag color; // 変数宣言の際にも enum が必要

  // 列挙型への代入
  color = BLUE;
  wprintf(L"%d: %ls\n", color, COLOR_NAME_TABLE[color]);
  color = 4;
  wprintf(L"%d: %ls\n", color, COLOR_NAME_TABLE[color]);

  // 直接、列挙定数を使う
  wprintf(L"%d: %ls\n", WHITE, COLOR_NAME_TABLE[WHITE]);

  // すべて列挙する
  for (int i = 0; i < COLOR_NUM; ++i)
  {
    wprintf(L"%d: %ls\n", i, COLOR_NAME_TABLE[i]);
  }
}
