#include <iostream>
#include <iomanip>
#include <numbers>
#include <vector>

int main()
{
  // 1. 標準出力 | std::cout
  // 1.1. 概要
  // std::cout は標準出力ストリームに関連付けられたグローバルオブジェクト
  int n = 222;
  std::string s = "hello";
  std::cout << 111 << ' ' << n << '\n';
  std::cout << s << '\n';
  std::cout << "world\n";

  // タプルやコンテナの多くは、標準ではそのまま出力できない
  std::vector<int> v1 = {1, 2, 3, 4, 5};
  // std::cout << v << '\n'; // コンパイルエラー
  for (const auto &elem : v1)
  {
    std::cout << elem << ' ';
  }
  std::cout << '\n';

  // 標準入力 | std::cin
  // 2.1. 概要
  int a, b, c;
  std::cin >> a >> b >> c; // 入力時は、数どうしは空白文字（半角スペース、タブ、改行）で区切る
  std::cout << (a + b + c) << '\n';
  // タプルやコンテナの多くは、標準ではそのまま直接入力はできない
  int N;
  std::cin >> N;
  std::vector<int> v2(N);
  // std::cin >> v; // コンパイルエラー
  for (auto &elem : v2)
  {
    // std::cin >> elem;
  }

  // 3. 標準入出力の高速化
  // ① std::cin が自動で std::cout のフラッシュを実行することを無効化する
  //    std::cin.tie(nullptr);
  // ② std::cout や std::cin が、C 言語の入出力関数 printf, scanf とバッファを同期することを無効化する
  //    std::ios_base::sync_with_stdio(false);
  // ① と ② の設定を、プログラムで標準入出力を行う前に 1 回だけ行うことで、以降の標準入出力の処理時間を短縮できる
  std::cin.tie(0)->sync_with_stdio(0);

  // 4. マニピュレータ
  // 出力ストリームに対して「マニピュレータ」と呼ばれるオブジェクトを送ることで、特定の設定を適用できる
  // 4.5 浮動小数点数の出力形式を固定小数点にする
  std::cout << std::numbers::pi << '\n'; // 3.14159
  std::cout << std::fixed << std::setprecision(10);
  std::cout << std::numbers::pi << '\n'; // 3.1415926536
  std::cout << std::fixed << std::setprecision(3);
  std::cout << 123.4567 << '\n'; // 123.457
}
