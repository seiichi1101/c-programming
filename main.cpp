#include <iostream>
#include <vector>
using namespace std;

int main() {
  cout << "Hello, World!" << endl;
  vector<int> test = {1, 2, 3};
  for (auto &i : test) {
    cout << i << ",";
  }
  // 古いコンパイラではエラーや未定義の動作となる（c++11以降では「一時オブジェクトの寿命延長」があるので問題ない）
  for (auto &i : vector<int>{1, 2, 3}) {
    cout << i << ",";
  }
  cout << endl;
}
