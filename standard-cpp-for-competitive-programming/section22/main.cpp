#include <iostream>
#include <vector>
#include <utility>   // std::swap()
#include <algorithm> // std::sort()

/// @brief Union-Find 木
/// @note 1.4 高速化 + 省メモリ化
/// @see https://zenn.dev/reputeless/books/standard-cpp-for-competitive-programming/viewer/union-find
class UnionFind
{
public:
  UnionFind() = default;

  /// @brief Union-Find 木を構築します。
  /// @param n 要素数
  explicit UnionFind(size_t n)
      : m_parentsOrSize(n, -1) {}

  /// @brief 頂点 i の root のインデックスを返します。
  /// @param i 調べる頂点のインデックス
  /// @return 頂点 i の root のインデックス
  int find(int i)
  {
    if (m_parentsOrSize[i] < 0)
    {
      return i;
    }

    // 経路圧縮
    return (m_parentsOrSize[i] = find(m_parentsOrSize[i]));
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
      // union by size (小さいほうが子になる）
      if (-m_parentsOrSize[a] < -m_parentsOrSize[b])
      {
        std::swap(a, b);
      }

      m_parentsOrSize[a] += m_parentsOrSize[b];
      m_parentsOrSize[b] = a;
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

  /// @brief i が属するグループの要素数を返します。
  /// @param i インデックス
  /// @return i が属するグループの要素数
  int size(int i)
  {
    return -m_parentsOrSize[find(i)];
  }

private:
  // m_parentsOrSize[i] は i の 親,
  // ただし root の場合は (-1 * そのグループに属する要素数)
  std::vector<int> m_parentsOrSize;
};

/// @brief 辺
struct Edge
{
  /// @brief 辺の一方の頂点
  int u;

  /// @brief 辺のもう一方の頂点
  int v;

  /// @brief 辺の重み
  long long cost;

  bool operator<(const Edge &other) const
  {
    return (cost < other.cost);
  }
};

int main()
{
  // 1. 最小全域木 / 最大全域木のテンプレート
  // 無向連結グラフの全域木は、グラフが連結であるという条件を保ったまま辺を消去して得られる木のことです。
  // 最小全域木は、全域木を構成する辺のコスト（重み）の総和が最小となるもののことを指します。
  // 最小全域木は、グラフの辺を、コストが小さい順に、閉路を作らないように採用していく、という貪欲法で求められます。
  // このアルゴリズムはクラスカル法と呼ばれます
  // https://dai1741.github.io/maximum-algo-2012/docs/minimum-spanning-tree/

  // 1.1 クラスカル法で最小全域木の辺の重みの総和を求める
  // 頂点数 V, 辺数 E
  int V, E;
  std::cin >> V >> E;

  // 辺
  std::vector<Edge> edges(E);

  for (auto &edge : edges)
  {
    // std::cin >> edge.u >> edge.v >> edge.cost;
    //--edge.u; --edge.v;
  }

  // 辺をコストの小さい順にソート
  std::sort(edges.begin(), edges.end());

  // Union-Find 木
  UnionFind uf(V);

  // 最小全域木の辺の重みの総和
  long long sum = 0;

  // コストが小さい順に並んだ各辺について
  for (const auto &edge : edges)
  {
    // この辺を加えても閉路にならない場合
    // この辺の両端のノードを加えても、同じ親とならない（＝閉路ではない）
    if (!uf.connected(edge.u, edge.v))
    {
      // グループに加える
      uf.merge(edge.u, edge.v);

      // 辺のコストを加算
      sum += edge.cost;
    }
  }

  std::cout << sum << '\n';
}
