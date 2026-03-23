#include <iostream>
#include <vector>
#include <numeric> // std::iota()

/// @brief Union-Find 木
/// @note 1.1 シンプルな実装
/// @see https://zenn.dev/reputeless/books/standard-cpp-for-competitive-programming/viewer/union-find
class UnionFind
{
public:
  UnionFind() = default;

  /// @brief Union-Find 木を構築します。
  /// @param n 要素数
  explicit UnionFind(size_t n)
      : m_parents(n)
  {
    std::iota(m_parents.begin(), m_parents.end(), 0);
  }

  /// @brief 頂点 i の root のインデックスを返します。
  /// @param i 調べる頂点のインデックス
  /// @return 頂点 i の root のインデックス
  int find(int i)
  {
    if (m_parents[i] == i)
    {
      return i;
    }

    // 経路圧縮
    return (m_parents[i] = find(m_parents[i]));
  }

  /// @brief a のグループと b のグループを統合します。
  /// @param a 一方のインデックス
  /// @param b 他方のインデックス
  void merge(int a, int b)
  {
    a = find(a);
    b = find(b);

    if (a != b)
    {
      m_parents[b] = a;
    }
  }

  /// @brief a と b が同じグループに属すかを返します。
  /// @param a 一方のインデックス
  /// @param b 他方のインデックス
  /// @return a と b が同じグループに属す場合 true, それ以外の場合は false
  bool connected(int a, int b)
  {
    return (find(a) == find(b));
  }

private:
  // m_parents[i] は i の 親,
  // root の場合は自身が親
  std::vector<int> m_parents;
};

int main()
{
  // 1. Union - Find のテンプレート
  // Union Findについてはこちら: https://algo-method.com/descriptions/132
  // 1.1 シンプルな実装
  UnionFind uf(5);
  std::cout << uf.connected(0, 3) << std::endl;
  uf.merge(3, 2);
  uf.merge(0, 2);
  std::cout << uf.connected(0, 3) << std::endl;

  return 0;
}
