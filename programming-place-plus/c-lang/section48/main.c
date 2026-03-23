#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <errno.h>
#include <float.h>
#include <assert.h>

void pow_test(double x, double y)
{
  errno = 0;
  double result = pow(x, y);
  if (errno == EDOM)
  {
    printf("定義域エラーが発生しました: %lf\n", result);
  }
  else if (errno == ERANGE)
  {
    printf("値域エラーが発生しました: %lf\n", result);
  }
  else
  {
    printf("%lf\n", result);
  }
}

void sqrt_test(double x)
{
  errno = 0;
  double result = sqrt(x);
  if (errno == EDOM)
  {
    printf("定義域エラーが発生しました: %lf\n", result);
  }
  else
  {
    printf("%lf\n", result);
  }
}

int get_digits(int n)
{
  if (n == 0)
  {
    return 1;
  }
  errno = 0;
  double result = log10(abs(n));
  assert(errno == 0);
  return (int)result + 1;
}

int main(int argc, char *argv[])
{
  // 数学関数 🔗
  // 数学関数のほとんどは、<math.h> で宣言されている
  // gcc で <math.h> の関数を使うときには、コンパイルオプションに -lm を追加する必要がある

  // 絶対値 🔗
  printf("%lf\n", fabs(1.0)); // <math.h>の関数
  printf("%lf\n", fabs(-1.0));
  printf("%lf\n", fabs(0.0));
  printf("%d\n", abs(1)); // <stdlib.h>の関数
  printf("%d\n", abs(-1));
  printf("%d\n", abs(INT_MIN)); // 未定義の結果を返す可能性がある
  printf("%d\n", abs(INT_MIN + 1));

  // べき乗 🔗
  pow_test(2.0, 3.0);      // OK
  pow_test(2.0, 0.0);      // OK (0以外を 0乗すると、つねに 1.0)
  pow_test(0.0, 2.0);      // OK (0 を n乗すると、つねに 0.0)
  pow_test(2.0, -3.0);     // OK
  pow_test(-2.0, 3.0);     // OK
  pow_test(0.0, 0.0);      // 定義域エラー (1.0 のこともある)
  pow_test(0.0, -2.0);     // 値域エラー
  pow_test(-2.0, 1.5);     // 定義域エラー
  pow_test(DBL_MAX, 2.0);  // 値域エラー
  pow_test(DBL_MIN, -2.0); // 値域エラー

  // 平方根 🔗
  sqrt_test(9.0);  // OK
  sqrt_test(-9.0); // 定義域エラー
  sqrt_test(0.0);  // OK

  // 近い整数を得る（丸め関数） 🔗
  printf("%lf\n", ceil(10.1)); // 切り上げ
  printf("%lf\n", ceil(10.9));
  printf("%lf\n", ceil(-10.1));
  printf("%lf\n", ceil(-10.9));
  printf("%lf\n", floor(10.1)); // 切り下げ
  printf("%lf\n", floor(10.9));
  printf("%lf\n", floor(-10.1));
  printf("%lf\n", floor(-10.9));
  printf("%lf\n", round(10.1)); // 四捨五入
  printf("%lf\n", round(10.9));
  printf("%lf\n", round(-10.1));
  printf("%lf\n", round(-10.9));
  printf("%lf\n", trunc(10.1)); // 少数以下を切り捨て
  printf("%lf\n", trunc(10.9));
  printf("%lf\n", trunc(-10.1));
  printf("%lf\n", trunc(-10.9));
  printf("%lf\n", nearbyint(10.1)); // 現在の丸め方向 (rounding direction) にしたがって、小数点以下を丸めた整数を返す
  printf("%lf\n", nearbyint(10.9));
  printf("%lf\n", nearbyint(-10.1));
  printf("%lf\n", nearbyint(-10.9));

  // 対数 🔗
  printf("%d\n", get_digits(0));
  printf("%d\n", get_digits(1));
  printf("%d\n", get_digits(100));
  printf("%d\n", get_digits(10000000));
  printf("%d\n", get_digits(-1));
  printf("%d\n", get_digits(-100));
  printf("%d\n", get_digits(-10000000));

  // 三角関数 🔗
#define PI 3.14159265358979323846
#define DEG_TO_RAD(deg) ((deg) / 180.0 * (PI)) // 度からラジアンへの変換
  // sin
  double deg = -180.0;
  for (int i = 0; i <= 8; ++i)
  {
    printf("sin(%.1f) = %lf\n", deg, sin(DEG_TO_RAD(deg)));
    deg += 45.0;
  }
  deg = -180.0;
  for (int i = 0; i <= 8; ++i)
  {
    printf("cos(%.1f) = %lf\n", deg, cos(DEG_TO_RAD(deg)));
    deg += 45.0;
  }

  deg = -180.0;
  for (int i = 0; i <= 8; ++i)
  {
    printf("tan(%.1f) = %lf\n", deg, tan(DEG_TO_RAD(deg)));
    deg += 45.0;
  }
}
