#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>

int main()
{
  // std::string
  //
  // 1. std::string の構造
  // std::string の内部では char 型の動的配列が実装されている
  // ただし、文字列操作のための最適化や、C 言語との互換を保つための処理が行われているため、std::vecotr<char> とは少し異なる実装になっている
  // ざっくりした内部構造
  // struct string
  // {
  //   char *m_ptr;                 // 確保したメモリの先頭を指すポインタ
  //   size_t m_size;               // 格納している文字列の長さ
  //   size_t m_allocated_capacity; // 動的確保した配列に格納できる文字列の最大の長さ

  //   static constexpr size_t LocalCapacity = 15; // 動的確保不要で格納できる文字列の最大の長さ
  //   char m_local_buffer[LocalCapacity + 1];     // 文字列の長さが LocalCapacity 以下の場合、動的確保の代わりに使う配列
  // };

  // 2. C 言語の文字列との相互運用性
  // 2.1 .c_str() を使用する
  std::string s21 = "hello";
  printf("%s\n", s21.c_str()); // NULL 終端されているおかげで、C 言語の関数で使うことができる

  // 2.2 文字列リテラルは std::string 型ではない
  // C++ の文字列リテラルは const char[] 型、つまり読み取り専用の char 型の配列
  // その配列は NULL 終端されており、C 言語の文字列リテラルの仕様をおおよそ引き継いだもの
  const char *s22 = "hello"; // 's' は `const char[6]` 型へのポインタ

  // 3. std::string の構築
  // 3.1 文字列リテラルから構築する
  std::string s31 = "abc";
  std::cout << s31 << '\n';        // 保持している文字列を出力する
  std::cout << s31.size() << '\n'; // 要素数を出力する

  // 3.2 (個数) × (文字) で構築する
  std::string s32(5, 'a'); // 5 個の 'a'
  std::cout << s32 << '\n';
  std::cout << s32.size() << '\n';

  // 3.3 別の std::string から構築する
  // 別の std::string オブジェクトをコピーして新しい std::string を構築する
  std::string s33 = "abc";
  std::string t33 = s33; // s の値をコピーする
  std::cout << t33 << '\n';
  std::cout << t33.size() << '\n';
  std::cout << s33 << '\n';        // コピー元は変化していない
  std::cout << s33.size() << '\n'; // コピー元は変化していない

  // 3.4 複数の文字から構築する
  char c341 = 'a';
  char c342 = 'b';
  char c343 = 'c';
  std::string s = {c341, c342, c343};
  std::cout << s << '\n';
  std::cout << s.size() << '\n';

  // 3.5 空の文字列
  std::string s35;                 // 空の文字列を構築する
  std::cout << s35 << '\n';        // 出力する（何も表示されない）
  std::cout << s35.size() << '\n'; // 長さは 0

  // 4. std::string への入力
  // 5. 文字列の長さ
  // 6. std::string への代入
  // 7. std::string の比較
  // 8. 基本的なループによる各要素へのアクセス
  // 9. ビューを用いたアクセス
  // 10. std::vector への追加
  // 11. 要素の削除
  // 12. std::vector の交換
  // 13. std::vector のイテレータ
  // 14. std::vector<bool> の注意
}
