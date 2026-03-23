#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>

int main()
{
  // std::vector
  //
  // 1. std::vector の特徴
  // C++ では new やスマートポインタを使って動的配列を扱うこともできますが、std::vector が最も簡潔に、かつ安全に動的配列を扱うことが可能

  // 1.1 高速なランダムアクセス
  // std::vector はメモリ上で要素を連続した領域に格納するため、各要素へのランダムアクセスを高速に行える

  // 1.2 メモリの動的確保戦略
  // 初期状態でのメモリは、必要な要素数分だけ確保さる
  // 要素数が増えると、より大きなメモリ領域が確保され、既存の要素は新しい領域にコピーさる
  // この際、新たに確保するメモリ領域のサイズは通常、旧領域の 1.5 倍から 2 倍に設定されており、これによって頻繁なメモリの再確保を抑制している
  // このため、.push_back() による要素追加は、償却計算量（ならし計算量）はO(1)
  //  一方で、配列の先頭または途中での要素の追加・削除は、それ以降の要素が移動する必要があるため、非効率はO(N)

  // 2. std::vector の構築
  // 2.1 リストから構築する
  std::vector<int> numbers21 = {10, 20, 50, 100};
  std::cout << numbers21.size() << '\n'; // 要素数を出力する
  for (const auto &number : numbers21)
  {
    std::cout << number << ' '; // 格納している要素を出力する
  }
  std::cout << '\n';

  std::vector<std::string> words21 = {"apple", "bird", "cat"};
  std::cout << words21.size() << '\n'; // 要素数を出力する
  for (const auto &word : words21)
  {
    std::cout << word << ' '; // 格納している要素を出力する
  }
  std::cout << '\n';

  struct Point
  {
    int x, y;
  };
  std::vector<Point> points21 = {{33, 44}, {55, 66}};
  std::cout << points21.size() << '\n'; // 要素数を出力する
  for (const auto &point : points21)
  {
    std::cout << '(' << point.x << ", " << point.y << ") "; // 格納している要素を出力する
  }
  std::cout << '\n';

  // 2.2 (個数) × (要素) で構築する
  std::vector<int> numbers22(5, 100);    // 5 個の int(100)
  std::cout << numbers22.size() << '\n'; // 要素数を出力する
  for (const auto &number : numbers22)
  {
    std::cout << number << ' ';
  }
  std::cout << '\n';

  std::vector<std::string> words22(3, "apple"); // 3 個の std::string("apple");
  std::cout << words22.size() << '\n';          // 要素数を出力する
  for (const auto &word : words22)
  {
    std::cout << word << ' ';
  }
  std::cout << '\n';

  // 2.3 要素の個数だけを指定して構築する
  std::vector<int> numbers23(5);         // 5 個の int()
  std::cout << numbers23.size() << '\n'; // 要素数を出力する
  for (const auto &number : numbers23)
  {
    std::cout << number << ' ';
  }
  std::cout << '\n';

  std::vector<std::string> words23(3); // 3 個の std::string()
  std::cout << words23.size() << '\n'; // 要素数を出力する
  for (const auto &word : words23)
  {
    std::cout << word << ',';
  }
  std::cout << '\n';

  // 3. std::vector への入力
  // 4. std::vector の要素数
  // 5. std::vector への代入
  // 6. std::vector の比較
  // 7. 要素へのアクセス
  // 8. 基本的なループによる各要素へのアクセス
  // 9. ビューを用いたアクセス
  // 10. std::vector への追加
  // 11. 要素の削除
  // 12. std::vector の交換
  // 13. std::vector のイテレータ
  // 14. std::vector<bool> の注意
}
