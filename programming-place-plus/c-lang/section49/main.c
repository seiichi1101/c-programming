#include <stdio.h>

void and_test(unsigned int a, unsigned int b)
{
  printf("0x%02x & 0x%02x => 0x%02x\n", a, b, (a & b));
  printf("%d & %d => %d\n", a, b, (a & b));
}

void or_test(unsigned int a, unsigned int b)
{
  printf("0x%02x | 0x%02x => 0x%02x\n", a, b, (a | b));
  printf("%d | %d => %d\n", a, b, (a | b));
}

void not_test(unsigned int a)
{
  printf("~0x%08x => 0x%08x\n", a, ~a);
}

void xor_test(unsigned int a, unsigned int b)
{
  unsigned int ans = a ^ b;

  printf("0x%02x ^ 0x%02x => 0x%02x\n", a, b, ans);
  printf("0x%02x ^ 0x%02x => 0x%02x\n", ans, a, (ans ^ a)); // ２度繰り返すと元に戻せる
  printf("0x%02x ^ 0x%02x => 0x%02x\n", ans, b, (ans ^ b));
  printf("\n");
}

void l_shift_test(unsigned int a, unsigned int b)
{
  printf("0x%02x << %u => 0x%02x\n", a, b, (a << b));
}

void r_shift_test(unsigned int a, unsigned int b)
{
  printf("0x%02x >> %u => 0x%02x\n", a, b, (a >> b));
}

int main()
{
  // ビット演算 🔗
  // ビット演算子が適用できるのは、整数型に対してのみ

  // ビット積（AND） 🔗
  and_test(0x0f, 0x01); // 00001111 && 00000001 = 00000001
  and_test(0x0f, 0x0f);
  and_test(0x0f, 0x00);
  and_test(0x0f, 0xaa);
  and_test(0x0f, 0xff);
  printf("\n");

  // ビット和（OR） 🔗
  or_test(0x0f, 0x01); // 00001111 && 00000001 = 00001111
  or_test(0x0f, 0x0f);
  or_test(0x0f, 0x00);
  or_test(0x0f, 0xaa);
  or_test(0x0f, 0xff);
  printf("\n");

  // ビット否定（NOT） 🔗
  not_test(0x00);
  not_test(0x01);
  not_test(0x07);
  not_test(0xF0);
  not_test(0xFF);
  printf("\n");

  // ビット単位排他的論理和（XOR） 🔗
  xor_test(0x0f, 0x01); // 00001111 ^ 00000001 = 00001110
  xor_test(0x0f, 0x0f);
  xor_test(0x0f, 0x00);
  xor_test(0x0f, 0xaa);
  xor_test(0x0f, 0xff);
  printf("\n");

  // シフト演算 🔗
  l_shift_test(0x0f, 1); // left shift: 0001111 << 1 = 0011110
  l_shift_test(0x0f, 4);
  l_shift_test(0x0f, 5);
  r_shift_test(0x0f, 1); // right shift: 0001111 >> 1 = 00000111
  r_shift_test(0x0f, 4);
  r_shift_test(0x0f, 0);
  printf("\n");
}
