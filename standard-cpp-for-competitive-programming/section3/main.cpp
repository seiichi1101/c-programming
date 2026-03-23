#include <iostream>

int Add(int a, int b)
{
  return (a + b);
}

struct Point
{
  int x;
  int y;
};

int main()
{
  Point p{10, 20};
  std::cout << Add(p.x, p.y) << '\n';
}
