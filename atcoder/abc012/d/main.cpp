#include <iostream>
#include <vector>
#include <algorithm>

constexpr long long INF = (1LL << 60);

bool FloydWarshall(std::vector<std::vector<long long>> &distances)
{
  const size_t v = distances.size();

  for (size_t i = 0; i < v; i++)
  {
    for (size_t from = 0; from < v; from++)
    {
      for (size_t to = 0; to < v; to++)
      {
        if ((distances[from][i] < INF) && (distances[i][to] < INF))
        {
          distances[from][to] = std::min(distances[from][to], (distances[from][i] + distances[i][to]));
        }
      }
    }
  }

  for (size_t i = 0; i < v; i++)
  {
    if (distances[i][i] < 0)
    {
      return true;
    }
  }

  return false;
}

int main()
{
  int N, M;
  std::cin >> N >> M;

  std::vector<std::vector<long long>> distances(N, std::vector<long long>(N, INF));
  for (size_t i = 0; i < M; i++)
  {
    int A, B, cost;
    std::cin >> A >> B >> cost;
    A--;
    B--;
    distances[A][B] = distances[B][A] = cost;
  }

  for (int i = 0; i < N; ++i)
  {
    distances[i][i] = 0;
  }

  FloydWarshall(distances);

  long long ans = INF;
  for (size_t from = 0; from < N; from++)
  {
    ans = std::min(ans, *std::max_element(distances[from].begin(), distances[from].end()));
  }
  std::cout << ans << std::endl;

  return 0;
}
