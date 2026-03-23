#include <stdio.h>

int main(void)
{
  int value = 2;

  // switch case
  switch (value)
  {
  case 0:
    puts("Good morning.");
    break;
  case 1:
    puts("Hello.");
    break;
  case 2:
    puts("Good evening.");
    break;
  default:
    puts("???");
    break;
  }

  // fall through
  switch (value)
  {
  case 0:
    puts("Good morning.");
  case 1:
    puts("Hello.");
  case 2:
    puts("Good evening.");
  default:
    puts("???");
  }

  switch (value + 1)
  {
  case 0:
    break;
  case 1:
    printf("*\n");
    break;
  case 1 + 1:
    printf("**\n");
    break;
  default:
    printf("\n");
    break;
  }
}
