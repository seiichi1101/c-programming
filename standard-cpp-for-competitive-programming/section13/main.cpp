#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <numeric>

int main()
{
  // <numeric>
  //
  // 1. 範囲の集計
  // 1.1 配列の要素の和を計算する（順不同）
  // std::reduce(itFirst, itLast) は、イテレータで指定した範囲 [itFirst, itLast) の値を順不同で + で足していった結果（合計）を返します。
  std::vector<int> v11 = {1, 2, 3, 4, 5};
  int a11 = std::reduce(v11.begin(), v11.end());
  std::cout << a11 << '\n';

  // 1.2 配列の要素の和を、型を指定して計算する（順不同）
  std::vector<int> v12(10, 500000000);
  long long b12 = std::reduce(v12.begin(), v12.end(), 0LL); // long long 型で計算する
  std::cout << b12 << '\n';

  // 1.3 配列の要素の和を、型を指定して計算する（順序を保証）
  std::vector<std::string> v13 = {"a", "b", "c", "d", "e", "f"};
  std::string a13 = std::reduce(v13.begin(), v13.end());
  std::cout << a13 << '\n'; // abcdef になることが保証されない（defabc になるかもしれない）
  std::string b13 = std::accumulate(v13.begin(), v13.end(), std::string());
  std::cout << b13 << '\n'; // abcdef になることが保証される

  // 1.4 累積和を求める
  std::vector<int> v14 = {1, 2, 3, 4, 5};
  std::vector<int> sums14 = {0};                                        // 最初の要素として 0 を入れておく
  std::partial_sum(v14.begin(), v14.end(), std::back_inserter(sums14)); // 累積和の結果を sums の末尾に都度追加していく
  for (const auto &sum : sums14)
  {
    std::cout << sum << ' ';
  }
  std::cout << '\n';

  // 2. 数列の作成
  // 2.1 配列の要素を 1 ずつ増えていく値で埋める
  std::vector<int> numbers21(10);
  std::iota(numbers21.begin(), numbers21.end(), 0); // 0, 1, ... をセットする
  for (const auto &number : numbers21)
  {
    std::cout << number << ' ';
  }
  std::cout << '\n';

  // 2.2 配列や文字列を 'a' ～ 'z' で埋める
  std::vector<char> v22(26);
  std::iota(v22.begin(), v22.end(), 'a'); // 'a', 'b', ... をセットする
  for (const auto &ch : v22)
  {
    std::cout << ch;
  }
  std::cout << '\n';

  std::string s22(26, 'a');               // 26 個の 'a' で初期化する
  std::iota(s22.begin(), s22.end(), 'a'); // 'a', 'b', ... をセットする
  std::cout << s22 << '\n';

  // 3. 最大公約数と最小公倍数
  // 3.1 最大公約数を求める
  std::cout << std::gcd(100, 150) << '\n';
  std::cout << std::gcd(1234567890LL, 9876543210LL) << '\n';

  // 3.2 最小公倍数を求める
  std::cout << std::lcm(100, 150) << '\n';
  std::cout << std::lcm(1234567890LL, 9876543210LL) << '\n';
}
