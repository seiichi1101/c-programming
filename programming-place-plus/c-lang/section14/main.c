#include <stdio.h>

int main(void)
{
  int score = 50;

  if (score == 100)
  {
    printf("***\n");
  }

  else if (score >= 70)
  {
    printf("**\n");
  }
  else if (score >= 40)
  {
    printf("*\n");
  }
}
