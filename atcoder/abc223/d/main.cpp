#include <iostream>
#include <vector>
#include <queue>

int main()
{
  int N, M;
  std::cin >> N >> M;

  // 依存関係を保持
  std::vector<std::vector<int>> fromTo(N);
  // 依存数をカウント
  std::vector<int> deps(N, 0);

  for (size_t i = 0; i < M; i++)
  {
    int from, to;
    std::cin >> from >> to;
    fromTo[from - 1].push_back(to - 1);
    deps[to - 1]++;
  }

  std::vector<int> result;

  // 入次数が 0 の頂点を管理するキュー（辞書順最小の結果を得るため、優先度付きキューを使用する）
  std::priority_queue<int, std::vector<int>, std::greater<>> q;
  for (int i = 0; i < static_cast<int>(fromTo.size()); ++i)
  {
    if (deps[i] == 0)
    {
      q.push(i);
    }
  }
  while (!q.empty())
  {
    const int from = q.top();
    q.pop();
    result.push_back(from);
    for (const auto &to : fromTo[from])
    {
      if (--deps[to] == 0)
      {
        q.push(to);
      }
    }
  }

  if (result.size() == N)
  {
    for (auto &&r : result)
    {
      std::cout << (r + 1) << " ";
    }
  }
  else
  {

    std::cout << -1;
  }

  return 0;
}
