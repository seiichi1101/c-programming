#include <stdio.h>
#include <string.h>

int main()
{
  puts("Please enter the your family name.");
  char full_name[80];
  fgets(full_name, sizeof(full_name), stdin);
  char family_name[40];
  char first_name[40];
  // sscanfで文字を取り出す
  sscanf(full_name, "%s%s", family_name, first_name);
  printf("%d\n", family_name[0]); // %d変換指定子で出力すると、文字がどんな整数で表現されているかが分かる
  printf("Hello, %c.%c\n", family_name[0], first_name[0]);

  char s1[5] = "abcde"; // ヌル文字が入るスペースがない（通常は自動で末端に追加される）
  char s2[10];
  // ヌル文字がないので、メモリ上の0（ヌル文字） が書き込まれている何処かまでを１つの文字列としてコピーする
  // 想定していた文字列の長さよりもずっと長い文字列をコピーすることになる
  // バッファオーバーフローにつながる可能性が高く、危険度
  strcpy(s2, s1);
  puts(s2);

  // おススメ: 初期化字の文字数によって、ヌル文字が付加された文字列分のメモリが確保される
  char str3[] = "abcde"; // OK. "abcde" + ヌル文字
}
