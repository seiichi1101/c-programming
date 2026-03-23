#include <stdio.h>
#include <time.h>

void process(void)
{
  char buf[80];

  puts("何か入力すると終了します。");
  fgets(buf, sizeof(buf), stdin);
}

int main()
{
  // プロセッサ時間 🔗
  // CPU Time
  clock_t begin1 = clock();
  process();
  clock_t end1 = clock();
  printf("result: %lf seconds\n", (double)(end1 - begin1) / CLOCKS_PER_SEC);

  // カレンダー時間（暦時間） 🔗
  // Wall Time
  time_t begin2 = time(NULL);
  process();
  time_t end2 = time(NULL);
  printf("result: %lf seconds\n", difftime(end2, begin2));

  // 協定世界時（UTC） 🔗
  time_t t1 = time(NULL);
  struct tm *utc = gmtime(&t1);
  printf("年       : %d\n", utc->tm_year);
  printf("月       : %d\n", utc->tm_mon);
  printf("日       : %d\n", utc->tm_mday);
  printf("曜日     : %d\n", utc->tm_wday);
  printf("時       : %d\n", utc->tm_hour);
  printf("分       : %d\n", utc->tm_min);
  printf("秒       : %d\n", utc->tm_sec);
  printf("通算日   : %d\n", utc->tm_yday);
  printf("季節時間 : %d\n", utc->tm_isdst);
  puts(asctime(utc));

  // ローカル時間 🔗
  time_t t2 = time(NULL);
  struct tm *cet = localtime(&t2);
  printf("年       : %d\n", cet->tm_year);
  printf("月       : %d\n", cet->tm_mon);
  printf("日       : %d\n", cet->tm_mday);
  printf("曜日     : %d\n", cet->tm_wday);
  printf("時       : %d\n", cet->tm_hour);
  printf("分       : %d\n", cet->tm_min);
  printf("秒       : %d\n", cet->tm_sec);
  printf("通算日   : %d\n", cet->tm_yday);
  printf("季節時間 : %d\n", cet->tm_isdst);
  puts(ctime(&t2));
}
