#include <stdio.h>

int main()
{
  puts("Please enter a string.");
  char input_string[100];
  fgets(input_string, sizeof(input_string), stdin);

  printf("%s", input_string);
  printf("%c", input_string[0]);
}
