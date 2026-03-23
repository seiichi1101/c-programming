#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>
#include <unordered_set>
#include <deque>

int main()
{
  // <algorithm>
  //
  // 1. 最小値と最大値
  // 1.1 二つの値のうち小さいほう・大きいほうの値を得る
  {
    int a = 30, b = 60;
    std::cout << std::ranges::min(a, b) << '\n';
    std::cout << std::ranges::max(a, b) << '\n';
  }
  {
    double a = 0.5, b = -10.5;
    std::cout << std::ranges::min(a, b) << '\n';
    std::cout << std::ranges::max(a, b) << '\n';
  }
  {
    std::string a = "apple", b = "bird";
    std::cout << std::ranges::min(a, b) << '\n';
    std::cout << std::ranges::max(a, b) << '\n';
  }
  {
    int a = 30;
    std::size_t b = 60;
    std::cout << std::ranges::min(a, static_cast<int>(b)) << '\n';
    std::cout << std::ranges::max(a, static_cast<int>(b)) << '\n';
  }

  // 1.2 三つ以上の値から最小値・最大値を得る
  {
    int a = 30, b = 60, c = 50;
    std::cout << std::ranges::min({a, b, c}) << '\n';
    std::cout << std::ranges::max({a, b, c}) << '\n';
  }
  {
    double a = 0.1, b = 0.2, c = 0.3, d = 0.4;
    std::cout << std::ranges::min({a, b, c, d}) << '\n';
    std::cout << std::ranges::max({a, b, c, d}) << '\n';
  }

  // 1.3 空でない範囲の中から最小・最大の要素を得る [🟢C++20]
  {
    std::vector<int> v = {30, 60, 50};
    std::cout << std::ranges::min(v) << '\n'; // 30
    std::cout << std::ranges::max(v) << '\n'; // 60
  }
  {
    std::deque<double> d = {0.1, 0.2, 0.3, 0.4};
    std::cout << std::ranges::min(d) << '\n'; // 0.1
    std::cout << std::ranges::max(d) << '\n'; // 0.4
  }
  {
    std::string s = "atcoder";
    std::cout << std::ranges::min(s) << '\n'; // 'a'
    std::cout << std::ranges::max(s) << '\n'; // 't'
  }
  {
    std::vector<int> v = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    std::cout << std::ranges::min(v | std::views::take(3)) << '\n'; // 最初の三つの範囲の最小値: 7
    std::cout << std::ranges::max(v | std::views::drop(3)) << '\n'; // 最初の三つを除いた範囲の最大値: 6
  }

  // 1.4 配列の中から最小の要素とその位置を得る
  // 1.5 配列の中から最大の要素とその位置を得る
  // 1.6 二つの値から小さいほうの値と大きいほうの値を一度に得る
  // 1.7 三つ以上の値から最小値と最大値を一度に得る
  // 1.8 空でない範囲の中から最小の要素と最大の要素を一度に得る [🟢C++20]
  // 1.9 配列の中から最小の要素と最大の要素、およびそれらの位置を一度に得る
  // 1.10 ある値を、指定した最小値と最大値の範囲に収めた値を得る
  // 2. 範囲に対する検索
  // 2.1 すべての要素が条件を満たすかを調べる
  // 2.2 条件を満たす要素があるかを調べる
  // 2.3 条件を満たす要素が存在しないかを調べる
  // 2.4 指定した値と等しい要素の個数を数える
  // 2.5 条件を満たす要素の個数を数える
  // 2.6 指定した値と等しい要素が最初に現れる位置を調べる
  // 2.7 条件を満たす要素が最初に現れる位置を調べる
  // 3. 範囲に対する一般的な操作
  // 3.1 範囲の要素を指定した値で埋める
  // 3.2 指定した値と等しい要素をすべて削除する (1) [🟢C++20]
  // 3.3 指定した値と等しい要素をすべて削除する (2)
  // 3.4 条件を満たす要素をすべて削除する (1) [🟢C++20]
  // 3.5 条件を満たす要素をすべて削除する (2)
  // 3.6 範囲の要素を逆順にする
  // 3.7 指定した要素を別の値で置き換える
  // 3.8 指定した条件を満たす要素を別の値で置き換える
  // 3.9 等しい値が隣同士にならないよう要素を削除する
  // 3.10 配列から重複する要素を無くす
  // 3.11 要素の前半と後半を入れ替える
  // 4. 範囲に対するソート
  // 4.1 配列の要素を昇順にソートする
  // 4.2 配列の要素を降順にソートする
  // 4.3 配列の要素を、特定のメンバ変数だけを見てソートする [🟢C++20]
  // 4.4 配列がソートされているかを調べる
  // 4.5 配列の要素について、上位 N 個までソートをする
  // 4.6 配列で N 番目に小さい要素を求める
  // 5. ソート済みの範囲に対する二分探索
  // 5.1 ある値を範囲に挿入するとして、ソートされた状態を維持できる最も左の位置 (lower_bound) を二分探索で取得する
  // 5.2 ある値を範囲に挿入するとして、ソートされた状態を維持できる最も右の位置 (upper_bound) を二分探索で取得する
  // 5.3 lower_bound と upper_bound の結果を同時に取得する
  // 5.4 指定した値と等しい要素が存在するかを調べる
  // 6. ソート済みの二つの範囲に対する集合演算
  // 6.1 指定した集合が部分集合であるかを調べる
  // 7. 順列
  // 7.1 順列を作成する
}
