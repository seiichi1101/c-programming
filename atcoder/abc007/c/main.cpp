#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <ranges>
#include <queue>

struct Point
{
  int x, y;
};

int main()
{
  int R, C;
  std::cin >> R >> C;
  int sy, sx;
  std::cin >> sy >> sx;
  int gy, gx;
  std::cin >> gy >> gx;
  --sy, --sx, --gy, --gx;

  std::vector<std::vector<int>> grid(R, std::vector<int>(C));
  std::vector<std::vector<int>> visit(R, std::vector<int>(C));
  for (auto &row : visit)
  {
    std::string line;
    std::cin >> line;
    for (size_t i = 0; i < line.length(); i++)
    {
      switch (line[i])
      {
      case '#':
        row[i] = -1;
        break;
      case '.':
        row[i] = 0;
        break;
      default:
        return 1;
        break;
      }
    }
  }

  std::queue<Point> queue;
  queue.push(Point{sy, sx});

  constexpr Point Offsets[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
  visit[sy][sx] = 1;
  while (!queue.empty())
  {
    // キューの先頭のマスの座標（現在地）
    const Point current = queue.front();
    queue.pop();

    // 上下左右の各マスを調べる
    for (const auto &offset : Offsets)
    {
      // 新たなマスの座標
      const int nx = (current.x + offset.x);
      const int ny = (current.y + offset.y);

      // 範囲外の場合はスキップする
      if ((nx < 0) || (C <= nx) || (ny < 0) || (R <= ny))
      {
        continue;
      }

      // 壁の場合はスキップする
      if (visit[ny][nx] < 0)
      {
        continue;
      }

      // すでに訪れている場合はスキップする
      if (visit[ny][nx] > 0)
      {
        continue;
      }

      // 新たなマスまでの距離を記録する
      grid[ny][nx] = (grid[current.y][current.x] + 1);
      visit[ny][nx] = 1;

      // 新たなマスをキューに追加する
      queue.emplace(nx, ny);
    }
  }

  std::cout << grid[gy][gx] << '\n';
  return 0;
}
