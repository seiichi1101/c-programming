#include <stdio.h>
#include <stdbool.h>
#include <string.h>
// struct タグ名
// {
//   型 メンバ名;
//   型 メンバ名;
//       :
// };

struct Student_tag
{
  char name[32];
  int grade;
  int class;
  int score;
};

static bool is_equal_student(struct Student_tag s1, struct Student_tag s2);
static void print_student_data(struct Student_tag student);

int main(void)
{
  struct Student_tag student1 = {"Sitou Takahashi", 2, 3, 80};
  struct Student_tag student2 = student1; // copy
  struct Student
  {
    char name[32];
    int class;
  } student3 = {"Arai Seiichi", 2};

  printf("name: %s\n", student2.name);

  struct Student_tag students[] =
      {
          {"Sitou Takahashi", 2, 3, 80},
          {"Arai Seiichi", 2, 3, 80},
          {"Miyake Rannna", 2, 3, 30},
      };
  for (size_t i = 0; i < sizeof(students) / sizeof(students[0]); i++)
  {
    printf("name: %s\n", students[i].name);
  };

  // 比較 🔗
  // 構造体の比較は直接行えない
  // student1 == student2 のように比較しようとしてもコンパイルエラーになりる
  // 構造体変数どうしで比較したい場合は、メンバ１つ１つを別個に比較する必要がある
  if (strcmp(student1.name, student2.name) == 0 && student1.grade == student2.grade && student1.class == student2.class && student1.score == student2.score)
  {
    puts("Equal.");
  }
  else
  {
    puts("Not equal.");
  };

  is_equal_student(student1, student2);

  // 要素指示子 🔗
  struct Student_tag student4 =
      {
          // 順不同
          .grade = 2,
          .score = 3,
          .name = "Arai Ranna",
          .class = 1,
      };

  // 複合リテラル 🔗
  print_student_data((struct Student_tag){"Takada Shinji", 3, 3, 65});

  // パディング 🔗
  // 構造体全体の大きさを sizeof演算子で調べてみると、メンバの大きさをすべて足し合わせたものよりも大きくなることがある
  // 下記の例では、 shortは2byte, charは1byte となるが、全体のstructのsizeは4になる
  // パディングがどの位置にどのように入るのかは、処理系定義による
  // ちなみにオブジェクトがコピーされる際はパディング部分ももちろんコピーされる
  struct Data_tag
  {
    short s;
    char c;
  };
  printf("sizeof(short) == %zu\n", sizeof(short));
  printf("sizeof(char) == %zu\n", sizeof(char));
  printf("sizeof(struct Data_tag) == %zu\n", sizeof(struct Data_tag));

  // 自己参照 🔗
  // 自己参照はできない（※やりたいならポインタを利用する）
  struct Student_tag_self_ref
  {
    int num;
    // struct Student_tag_self_ref other_student; // コンパイルエラー
  };

  // 構造体の入れ子 🔗
  struct Student_tag_nest
  {
    char name[32];
    int grade;
    int class;
    struct Score_tag
    {
      int math;
      int english;
    } score;
  };

  struct Student_tag_nest student_nest = {"Arai Seiichi", 2, 3, {72, 77}};
  printf("name: %s\n", student_nest.name);
  printf("grade: %d\n", student_nest.grade);
  printf("class: %d\n", student_nest.class);
  printf("math score: %d\n", student_nest.score.math);
  printf("english score: %d\n", student_nest.score.english);
}

static bool is_equal_student(struct Student_tag s1, struct Student_tag s2)
{
  return strcmp(s1.name, s2.name) == 0 && s1.grade == s2.grade && s1.class == s2.class
         && s1.score == s2.score;
}

static void print_student_data(struct Student_tag student)
{
  printf("name: %s\n", student.name);
  printf("grade: %d\n", student.grade);
  printf("class: %d\n", student.class);
  printf("score: %d\n", student.score);
}
