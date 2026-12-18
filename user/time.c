#include "kernel/types.h"
#include "user/user.h"

void
pad(int n)
{
  if(n < 10)
    printf("0");
  printf("%d", n);
}

int
main(void)
{
  long t = datee();

  int sec = t % 60;
  t /= 60;
  int min = t % 60;
  t /= 60;
  int hour = t % 24;
  long days = t / 24;

  int year = 1970;
  while(1){
    int days_in_year = ((year%4==0 && year%100!=0) || year%400==0) ? 366 : 365;
    if(days < days_in_year)
      break;
    days -= days_in_year;
    year++;
  }

  int mdays[] = {31,28,31,30,31,30,31,31,30,31,30,31};
  if((year%4==0 && year%100!=0) || year%400==0)
    mdays[1] = 29;

  int month = 0;
  while(days >= mdays[month]){
    days -= mdays[month];
    month++;
  }
  int day = days + 1;
  month++;

  printf("Дата:  ");
  pad(day);
  printf(".");
  pad(month);
  printf(".%d\n", year);

  printf("Время: ");
  pad(hour);
  printf(":");
  pad(min);
  printf(":");
  pad(sec);
  printf(" (МСК)\n");

  exit(0);
}