#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>
#include <unordered_set>

int main()
{
  // <unordered_set>
  // 同じ要素を 1 つまでしか持たない連想コンテナクラスで、ハッシュテーブルによって実装される
  // 要素の検索や追加、削除にかかる平均計算量はO(1)
  // std::set が要素をソートして保持するのに対し、std::unordered_set は、ハッシュ値に基づき、コンピュータにとって都合の良い任意の順序で要素を保持する
  // std::unordered_map は、キーと値のペアを要素として、キーを検索して値を取得するのに対し、std::unordered_set ではキーのみを要素とする

  // 2.1 リストから構築する
  // = { ... } の中に値を用意してハッシュテーブルを初期化します。
  // リスト内の値に重複がある場合、そのうちの最初だけが追加されます。
  // データ構造の性質上、リストに記述した要素の順序は保存されず、std:unordered_set 内では実装依存の並び順になります。
  // リストの要素の型は std::unordered_set<Type> の Type に合わせます。
  std::unordered_set<int> coins21 = {1, 5, 10, 50, 100, 500};
  std::cout << coins21.size() << '\n'; // 要素数を出力する
  for (const auto &coin : coins21)
  {
    std::cout << coin << '\n'; // 保持している要素を出力する
  }

  // リスト内に重複する値 "red" が存在することに注意
  std::unordered_set<std::string> colors21 = {"red", "red", "green", "blue", "yellow", "red"};
  std::cout << colors21.size() << '\n'; // 要素数を出力する
  for (const auto &color : colors21)
  {
    std::cout << color << '\n';
  }

  // 2.2 別の std::vector から構築する
  std::vector<int> vi22 = {1, 5, 10, 50, 100, 500, 1, 5, 5, 5, 5};
  std::unordered_set<int> coins22(vi22.begin(), vi22.end());
  std::cout << coins22.size() << '\n'; // 要素数を出力する
  for (const auto &coin : coins22)
  {
    std::cout << coin << '\n';
  }

  // 2.3 別の std::unordered_set から構築する
  std::unordered_set<std::string> vs23 = {"red", "green", "blue", "yellow"};
  std::unordered_set<std::string> colors23 = vs23; // 中身をコピー
  std::cout << colors23.size() << '\n';
  for (const auto &color : colors23)
  {
    std::cout << color << '\n';
  }
  std::cout << "---\n";
  std::cout << vs23.size() << '\n'; // 要素数を出力する（コピー元は変化していないことを確認する）
  for (const auto &s : vs23)        // 保持している要素を出力する（コピー元は変化していないことを確認する）
  {
    std::cout << s << '\n';
  }

  // 2.4 空のハッシュテーブル
  // 2.5 自分で定義した型を std::unordered_set の要素にする
  //
  // 3. std::unordered_set への入力
  // 3.1 入力された値を std::unordered_set に追加する (1)
  // 3.2 入力された値を std::unordered_set に追加する (2)
  // 3.3 入力された値を std::unordered_set に追加する (3)
  //
  // 4. std::unordered_set の要素数
  // 4.1 要素数を調べる
  // 4.2 空のハッシュテーブルであるかを調べる
  //
  // 5. std::unordered_set への代入
  // 5.1 別のリストを代入する
  // 5.2 別の std::unordered_set を代入する
  //
  // 6. std::unordered_set の比較
  // 6.1 保持する要素が、2 つのハッシュテーブル間で一致するかを調べる
  // 6.2 保持する要素が、2 つのハッシュテーブル間で違うかを調べる
  //
  // 7. 要素の検索
  // 7.1 ハッシュテーブルに指定したキーの要素があるか調べる [🟢C++20]
  // 7.2 ハッシュテーブルに指定したキーの要素があるか調べる（C++17 以前）
  //
  // 8. 要素へのアクセス
  // 8.1 範囲ベース for 文を使い、各要素にアクセスする
  //
  // 9. 要素の追加
  // 9.1 要素を 1 個追加する
  //
  // 10. 要素の削除
  // 10.1 指定した要素を削除する
  // 10.2 条件を満たす要素をすべて削除する
  // 10.3 全要素を消去する
  //
  // 11. std::unordered_set の入れ替え
  // 11.1 二つの std::unordered_set を交換する
  //
  // 12. std::unordered_set のイテレータ
  // 12.1 先頭位置のイテレータを取得する
  // 12.2 終端位置のイテレータを取得する
  //
  // 13. デフォルトのハッシュ関数についての注意
  // 13.1 デフォルトのハッシュ関数への Hack
}
