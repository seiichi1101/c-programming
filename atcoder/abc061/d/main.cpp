#include <iostream>
#include <vector>

constexpr long long INF = (1LL << 60);

struct Edge
{
  int from;
  int to;
  int cost;
};

bool BellmanFord(const std::vector<Edge> &edges, std::vector<long long> &distances, int startIndex)
{
  distances[startIndex] = 0;
  for (size_t i = 0; i < distances.size(); i++)
  {
    bool changed = false;

    for (auto &&edge : edges)
    {
      if (distances[edge.from] == INF)
      {
        continue;
      }
      const long long d = (distances[edge.from] + edge.cost);

      if (d < distances[edge.to])
      {
        distances[edge.to] = d;
        changed = true;
      }
    }

    if (!changed)
    {
      return false;
    }
  }

  for (size_t i = 0; i < distances.size(); ++i)
  {
    for (const auto &edge : edges)
    {
      if (distances[edge.from] == INF)
      {
        continue;
      }

      const long long d = (distances[edge.from] + edge.cost);

      if (d < distances[edge.to])
      {
        // 負閉路の影響を受ける頂点を -INF に
        distances[edge.to] = -INF;
      }
    }
  }

  return true;
}

int main()
{
  int N, M;
  std::cin >> N >> M;
  std::vector<Edge> edges(M);
  for (auto &&edge : edges)
  {
    std::cin >> edge.from >> edge.to >> edge.cost;
    --edge.from;
    --edge.to;
    edge.cost *= -1;
  }

  std::vector<long long> distances(N, INF);
  BellmanFord(edges, distances, 0);

  if (distances[N - 1] == -INF)
  {
    std::cout << "inf\n";
  }
  else
  {
    std::cout << -distances[N - 1] << '\n';
  }
}
