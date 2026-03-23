#include <stdio.h>
#include <wchar.h>

int main(int argc, char *argv[])
{
  // ワイド文字 🔗
  // ワイド文字は、環境が対応しているすべての文字が表現可能
  // ワイド文字はマルチバイト文字の「文字種によってサイズが変わる」という問題を解決するためのもの
  // マルチバイト文字を char型で表現するのに対し、ワイド文字は wchar_t型で表現する
  wchar_t ws[] = L"abcde"; // ワイド文字やワイド文字列のリテラルには、L というプリフィックスを付加する
  printf("%zu\n", sizeof(wchar_t));
  printf("%zu\n", sizeof(ws));
  printf("%zu\n", sizeof(L'x'));

  // ワイド文字を扱う標準ライブラリ関数 🔗
  // <wchar.h> にいろいろ定義されている
  wchar_t *wstr1 = L"wide string";
  wchar_t wstr2[] = L"ワイド文字列による日本語のテスト";
  wprintf(L"len: %zu\n", wcslen(wstr1));
  wprintf(L"len: %zu\n", wcslen(wstr2));
  wprintf(L"sizeof: %zu\n", sizeof(wstr1));
  wprintf(L"sizeof: %zu\n", sizeof(wstr2));
  if (wcscmp(wstr1, wstr2) != 0)
  {
    wcscpy(wstr2, wstr1);
  }
  wprintf(L"%ls\n", wstr1);
  wprintf(L"%ls\n", wstr2);

  // マルチバイト文字をワイド文字に変換する 🔗
  // int mbtowc(wchar_t* restrict pwc, const char* restrict s, size_t n);

  // ワイド文字をマルチバイト文字に変換する 🔗
  // int wctomb(char *s, wchar_t wc);

  // マルチバイト文字列をワイド文字列に変換する 🔗
  // size_t mbstowcs(wchar_t *restrict pwcs, const char *restrict s, size_t n);

  // ワイド文字列をマルチバイト文字列に変換する 🔗
  // size_t wcstombs(char* restrict s, const wchar_t* restrict pwcs, size_t n);
}
