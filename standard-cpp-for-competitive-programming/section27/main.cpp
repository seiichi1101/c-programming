#include <iostream>
#include <vector>
#include <utility>    // std::pair
#include <queue>      // std::priority_queue
#include <functional> // std::greater

constexpr long long INF = (1LL << 60);

// 辺の情報
struct Edge
{
  // 行先
  int to;

  // コスト
  int cost;
};

using Graph = std::vector<std::vector<Edge>>;

// { distance, from }
using Pair = std::pair<long long, int>;

// ダイクストラ法 (1.1 基本実装)
// distances は頂点数と同じサイズ, 全要素 INF で初期化しておく
void Dijkstra(const Graph &graph, std::vector<long long> &distances, int startIndex)
{
  // 「現時点での最短距離, 頂点」の順に取り出す priority_queue
  // デフォルトの priority_queue は降順に取り出すため std::greater を使って昇順にする
  std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> q;
  q.emplace((distances[startIndex] = 0), startIndex); // 初期オブジェクトの追加

  while (!q.empty())
  {
    const long long distance = q.top().first;
    const int from = q.top().second;
    q.pop();

    // 最短距離でなければ処理しない
    if (distances[from] < distance)
    {
      continue;
    }

    // 現在の頂点からの各辺について
    for (const auto &edge : graph[from])
    {
      // to までの新しい距離
      const long long d = (distances[from] + edge.cost);

      // d が現在の記録より小さければ更新
      if (d < distances[edge.to])
      {
        q.emplace((distances[edge.to] = d), edge.to);
      }
    }
  }
}
int main()
{
  // 1. ダイクストラ法のテンプレート
  // ダイクストラ法とは、各ノードへの最短経路を、始点の周辺から１個所ずつ 確定し、徐々に範囲を広げていく方法です。 グラフ中の全てのエッジの重みが0以上のときに利用できます。

  // 各地点までの距離を未確定とし、とりあえず∞
  //  (無限大)としておきます。
  // 始点の距離を0とおきます。
  // 未確定の地点の中から、距離が最も小さい地点を選んで、 その距離を「その地点までの最短距離」として確定します。
  // 直近で確定した地点から「直接つながっている」かつ 「未確定である」地点に対して、 直近で確定した場所を経由した場合の距離 を計算し、今までの距離よりも小さければ更新します。
  // 全ての地点が確定すれば終了です。そうでなければ3へ。

  // 1.1 基本実装
  int V = 4;
  int E = 5;
  int r = 0;

  Graph graph(V);
  // 0 1 1
  // 0 2 4
  // 1 2 2
  // 2 3 1
  // 1 3 5
  graph[0].push_back({1, 1});
  graph[0].push_back({2, 4});
  graph[1].push_back({2, 2});
  graph[2].push_back({3, 1});
  graph[1].push_back({3, 5});

  std::vector<long long> distances(V, INF);
  Dijkstra(graph, distances, r);

  for (const auto &distance : distances)
  {
    if (distance == INF)
    {
      std::cout << "INF\n";
    }
    else
    {
      std::cout << distance << '\n';
    }
  }
  return 0;
}
