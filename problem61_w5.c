#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct student
{
  char fname[100];
  char lname[100];
  int  year;
  int  age;
};

struct student class[]={
  {"Sean","Penn",2,21},
  {"Sean","Connery",4,25},
  {"Angelina","Jolie",3,22},
  {"Meryl","Streep",4,29},
  {"Robin","Williams",3,32},
  {"Bill","Gates",3,17},
  {"Jodie","Foster",4,25},
  {"John","Travolta",1,17},
  {"Isaac","Newton",2,19},
  {"Sarah","Palin",2,19}
};

/*
  @function compare_first_name
  @desc     So sanh ten (fname) cua hai ban ghi
*/
int compare_first_name(const void* a, const void* b)
{
  struct student* s1 = (struct student*)a;
  struct student* s2 = (struct student*)b;
  return strcmp(s1->fname, s2->fname);
}

/*
  @function compare_last_name
  @desc     So sanh ho (lname) cua hai ban ghi
*/
int compare_last_name(const void* a, const void* b)
{
  struct student* s1 = (struct student*)a;
  struct student* s2 = (struct student*)b;
  return strcmp(s1->lname, s2->lname);
}

/*
  @function apply
  @desc     Duyet qua mang va goi ham callback fp cho tung phan tu 
 */
void apply(struct student* sarr, int nrec, void (*fp)(void* prec, void* arg), void* arg)
{
  int i = 0;
  for(i = 0; i < nrec; i++)
    {
      /* Goi ham callback */
      fp(&sarr[i], arg);
    }
}

/* @function printrec
  @desc     In ban ghi sinh vien theo dinh dang cot
*/
void printrec(void* prec, void* arg)
{
  struct student* pstud = (struct student*)prec;
  printf("%-20s %-20s %2d %2d\n", pstud->fname, pstud->lname, pstud->year, pstud->age);
}

/* @function isolder
  @desc     Chi in ban ghi neu tuoi sinh vien lon hon gia tri trong arg
*/
void isolder(void* prec, void* arg)
{
  struct student* pstud = (struct student*)prec;
  int limit = *(int*)arg;
  
  if (pstud->age > limit) {
    // In dinh dang yeu cau
    printrec(prec, NULL);
  }
}

int main()
{
  int nstudents = sizeof(class) / sizeof(struct student);
  int age;

  puts("Raw records:");
  puts("-------------------------------");  
  apply(class, nstudents, printrec, NULL);

  /* Sap xep dua tren First Name */
  puts("\nSorted by first name:");
  puts("-------------------------------");  
  qsort(class, nstudents, sizeof(struct student), compare_first_name);
  apply(class, nstudents, printrec, NULL);

  /* Sap xep dua tren Last Name */
  puts("\nSorted by last name:");
  puts("-------------------------------");  
  qsort(class, nstudents, sizeof(struct student), compare_last_name);
  apply(class, nstudents, printrec, NULL);

  /* In nhung nguoi lon hon 20 tuoi */
  puts("\nPeople older than 20:");
  puts("-------------------------------");  
  age = 20;
  apply(class, nstudents, isolder, &age);
  
  return 0;
}