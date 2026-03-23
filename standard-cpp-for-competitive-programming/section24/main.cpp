#include <iostream>
#include <vector>

// Binary Indexed Tree (1.1 基本実装)
// 1-based indexing
class BIT
{
public:
  BIT() = default;

  // 長さ size の数列で初期化
  explicit BIT(size_t size) : m_bit(size + 1) {}

  // 数列で初期化
  explicit BIT(const std::vector<long long> &v) : BIT(v.size())
  {
    for (int i = 0; i < static_cast<int>(v.size()); ++i)
    {
      add((i + 1), v[i]);
    }
  }

  // 閉区間 [1, r] の合計を返す (1-based indexing)
  long long sum(int r) const
  {
    long long ret = 0;

    for (; 0 < r; r -= (r & -r)) // &は2進数計算で利用されるAND演算子。つまり最下位の1bitだけ取り除いている。マイナスは2の補数 ex) r -= (r & -r) => 7 -= (7 & -7) => 111 -= (111 & 001) => 111 -= 001
    {
      ret += m_bit[r];
    }

    return ret;
  }

  // 閉区間 [l, r] の合計を返す (1-based indexing)
  long long sum(int l, int r) const
  {
    return (sum(r) - sum(l - 1));
  }

  // 数列の i 番目の要素を加算 (1-based indexing)
  void add(int i, long long value)
  {
    for (; i < static_cast<int>(m_bit.size()); i += (i & -i))
    {
      m_bit[i] += value;
    }
  }

private:
  std::vector<long long> m_bit;
};

int main()
{
  // 1. Binary Indexed Tree のテンプレート
  // フェニック木 または Binary Indexed Tree (BIT) とは、部分和の計算と要素の更新の両方を効率的に行える木構造である。
  // ある配列に対して部分和を効率的に求められる（計算量でいうとO(log n)）上に、値の更新も効率的に行える木構造
  // https://qiita.com/iorn121/items/d3c24c4d4b014531b782

  // 1.1 基本実装
  std::vector<long long> input = {1, 2, 3, 4, 5, 6, 7, 8};
  BIT bit(input);
  std::cout << bit.sum(3, 7) << std::endl;
}
