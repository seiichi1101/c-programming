#include <string>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <string>
#include <queue>

int main()
{
  // トポロジカルソートは、有向非巡回グラフ（DAG）の頂点を一列に並べたとき、どの順番でノードを選択するかを決めるアルゴリズム
  // 依存関係のあるタスクの実行順序を決める際などに用いられる
  // Kahn のアルゴリズムは、トポロジカルソートを実現する代表的なアルゴリズムの 1 つ
  //
  // 有向非巡回グラフ（DAG）
  //  Directed Acyclic Graph
  //  グラフの辺が有向であり、閉路が存在しない（非巡回）
  //  DAG では、少なくとも 1 つのトポロジカル順序が必ず存在する
  //
  // Kahnのアルゴリズム
  // Youtube: https://youtu.be/C6v9E1-Ey3o
}

/// @brief Kahn のアルゴリズムでトポロジカルソートを行い、トポロジカル順序を返します。
/// @param graph 隣接リスト表現のグラフ
/// @return トポロジカル順序。閉路がある場合は空の配列
/// @note 出典:『競プロのための標準 C++』
std::vector<int> TopologicalSort(const std::vector<std::vector<int>> &graph)
{
  // 各頂点の入次数を管理する配列
  std::vector<int> indegrees(graph.size());

  // 入次数を計算する
  for (const auto &v : graph)
  {
    for (const auto &to : v)
    {
      ++indegrees[to];
    }
  }

  // 入次数が 0 の頂点を管理するキュー
  std::queue<int> q;

  // 現時点で入次数が 0 の頂点をすべてキューに追加する
  for (int i = 0; i < static_cast<int>(graph.size()); ++i)
  {
    if (indegrees[i] == 0)
    {
      q.push(i);
    }
  }

  // 結果（トポロジカル順序）を格納する配列
  std::vector<int> result;

  while (!q.empty())
  {
    // 入次数が 0 の頂点を 1 つ取り出す
    const int from = q.front();
    q.pop();

    // トポロジカル順序に追加する
    result.push_back(from);

    // その頂点から出る各辺について
    for (const auto &to : graph[from])
    {
      // その先の頂点の入次数を減らし、新たに 0 になったらキューに追加する
      if (--indegrees[to] == 0)
      {
        q.push(to);
      }
    }
  }

  // 閉路が存在する（頂点をすべて処理できていない）場合
  if (result.size() < graph.size())
  {
    // 空の配列を返す
    return {};
  }

  return result;
}
