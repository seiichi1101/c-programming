#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>
#include <unordered_set>
#include <deque>

int main()
{
  // <tuple>
  //
  // 1. std::tuple の基本
  // 1.1 複数の型の値の組
  // std::tuple は、複数の型の値の組を表すクラスです
  // 関数から複数の戻り値を返したり、複数の値の組の配列を std::vector で管理したりするときに、自分で新しく構造体を作る代わりとして使えます
  std::tuple<int, double, std::string> t111{100, 1.1, "aaa"}; // int, double, std::string 型の値の組
  std::tuple<std::string, int, int> t112{"bbb", 200, 300};    // std::string, int, int 型の値の組
  // std::string, int, int 型の値の組の配列
  std::vector<std::tuple<std::string, int, int>> v11 =
      {
          {"ccc", 400, 500},
          {"ddd", 600, 700},
      };

  // 1.2 型の個数
  // 0 個や 1 個の場合は、あえて std::tuple を使う意味はない
  std::tuple<> t121;
  std::tuple<int> t122{100};

  // 2 個の場合は std::pair を使ったほうが良い
  // std::tuple<std::string, int> p{ "abc", 100 };
  std::pair<std::string, int> p12{"abc", 100};

  // 1.3 タプルの組はコンパイル時に決まっていなければならない
  std::tuple<int, double, std::string> t13{100, 1.1, "aaa"};
  // このあと、t に 4 つ目の値として char を追加して t の要素を増やすようなことはできない

  // 1.4 型推論の利用（推奨しない）
  std::tuple t141{100, true, 2.5};

  // 2. std::tuple の要素へのアクセス
  // 2.1 インデックスを指定して要素へアクセスする
  // 2.2 型を指定して要素へアクセスする
  // 2.3 構造体を使ったほうが良いケース
  // 3. std::tuple の基本操作
  // 3.1 タプルの初期化
  // 3.2 タプルへの入力
  // 3.3 別のタプルを代入する
  // 3.4 関数の戻り値としてタプルを返す
  // 4. 構造化束縛
  // 4.1 タプルの要素を分解して別の変数に格納する
  // 4.2 構造化束縛の制約
  // 5. std::tuple の比較演算
  // 5.1 タプルの比較
  // 6. emplacement
  // 6.1 要素がタプルであるコンテナへの追加
  // 7. その他の機能
  // 7.1 すでにある変数にタプルをまとめて代入する
  // 7.2 std::tie() で一部の要素を無視する
  // 7.3 std::tie() を使って、構造体を比較できるようにする
  // 7.4 タプルの要素を引数にあてはめて関数を呼び出す
}
