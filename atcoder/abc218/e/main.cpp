#include <iostream>
#include <vector>
#include <utility>   // std::swap()
#include <algorithm> // std::sort()
#include <numeric>   // std::iota()

struct Edge
{
  int u;
  int v;
  int cost;

  bool operator<(const Edge &other) const
  {
    return (cost < other.cost);
  }
};

class UnionFind
{
public:
  UnionFind() = default;
  explicit UnionFind(size_t n) : m_parents(n, 0)
  {
  }

  int find(int i)
  {
    if (m_parents[i] == i)
    {
      return i;
    }
    m_parents[i] = find(m_parents[i]);
    return m_parents[i];
  }

  void merge(int a, int b)
  {
    a = find(a);
    b = find(b);

    if (a != b)
    {
      m_parents[a] = b;
    }
  }

  bool connected(int a, int b)
  {
    return (find(a) == find(b));
  }

private:
  std::vector<int> m_parents;
};

int main()
{
  int N, M;
  std::cin >> N >> M;
  std::vector<Edge> edges(M);
  int totalCost = 0;
  for (auto &&e : edges)
  {
    std::cin >> e.u >> e.v >> e.cost;
    --e.u;
    --e.v;

    totalCost += e.cost;
  }

  std::sort(edges.begin(), edges.end());
  UnionFind uf(N);

  for (auto &&e : edges)
  {
    if (!uf.connected(e.u, e.v))
    {
      uf.merge(e.u, e.v);
      totalCost -= e.cost;
    }
  }

  std::cout << totalCost;
}
