#include <iostream>
#include <vector>

constexpr long long INF = (1LL << 60);

// 辺
struct Edge
{
  int from;
  int to;
  int cost;
};

// ベルマンフォード法 (1.1 基本実装)
// 負閉路が存在する場合 true を返す
// distances は頂点数と同じサイズ, 全要素 INF で初期化しておく
bool BellmanFord(const std::vector<Edge> &edges, std::vector<long long> &distances, int startIndex)
{
  distances[startIndex] = 0;

  for (size_t i = 0; i < distances.size(); ++i)
  {
    bool changed = false;

    // 各辺について
    for (const auto &edge : edges)
    {
      // (INF + cost) は INF なので処理しない
      if (distances[edge.from] == INF)
      {
        continue;
      }

      // to までの新しい距離
      const long long d = (distances[edge.from] + edge.cost);

      // d が現在の記録より小さければ更新
      if (d < distances[edge.to])
      {
        distances[edge.to] = d;

        changed = true;
      }
    }

    // どの頂点も更新されなかったら終了
    if (!changed)
    {
      return false;
    }
  }

  // 頂点回数分だけループしても更新が続くのは, 負閉路が存在するから
  return true;
}

int main()
{
  // 1. ベルマンフォード法のテンプレート
  // Bellman-Ford法とは、グラフの二点間の最短距離を求めるアルゴリズム
  // 頂点の数をV、辺の数をEとした場合、計算量はO(VE)になる

  // 1.1 基本実装
}
