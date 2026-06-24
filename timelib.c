#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "timelib.h"

#define anzile 31536000
#define zilesec 86400
#define oresec 3600
#define minsec 60
#define a0 0
#define a1 1
#define a2 2
#define a3 3
#define a4 4
#define a5 5
#define a6 6
#define a7 7
#define a8 8
#define a9 9
#define a10 10
#define a11 11
#define a12 12
#define a15 15
#define a28 28
#define a29 29
#define a30 30
#define a31 31
#define a100 100
#define a365 365
#define a366 366
#define a400 400
#define a1970 1970
#define Nume 15

// TODO(aureliu.antonie) Task 1
TTime convertUnixTimestampToTime(unsigned int timestamp) {
TTime result;
timestamp %= zilesec;
result.hour = timestamp / oresec;
timestamp %= oresec;
result.min = timestamp / minsec;
timestamp %= minsec;
result.sec = timestamp;
return result;
}

// TODO(aureliu.antonie) Task 2
TDate convertUnixTimestampToDateWithoutLeapYears(unsigned int timestamp) {
TDate result;
result.year = timestamp / anzile + a1970;
timestamp %= anzile;
int a = 0;
int i = 1;
for(; i <= a12; i++) {
if(i == a1)
a = a31;
else if (i == a2)
a = a28;
else if (i == a3)
a = a31;
else if (i == a4)
a = a30;
else if (i == a5)
a = a31;
else if (i == a6)
a = a30;
else if (i == a7)
a = a31;
else if (i == a8)
a = a31;
else if (i == a9)
a = a30;
else if (i == a10)
a = a31;
else if (i == a11)
a = a30;
else
a = a31;

if(timestamp > a * zilesec) {
timestamp -= a * zilesec;
} else {
result.day = timestamp / zilesec + 1;
break;
}
}
result.month = i;
return result;
}

// TODO(aureliu.antonie) Task 3
TDate convertUnixTimestampToDate(unsigned int timestamp) {
TDate result;
int an = a1970;
while (an != a0) {
if (an % a4 == a0) {
if (an % a100 == a0 && an % a400 != a0) {
// 365 zile
if (timestamp > a365 * zilesec)
timestamp -= a365 * zilesec;
else
break;
} else {
// 366 zile
if (timestamp > a366 * zilesec)
timestamp -= a366 * zilesec;
else
break;
}
} else {
// 365 zile
if (timestamp > a365 * zilesec)
timestamp -= a365 * zilesec;
else
break;
}
an++;
}
result.year = an;
int b = 0;
if (an % a4 == 0 && !(an % a100 == 0 && an % a400 != 0))
b = a29;
else
b = a28;
int a = 0;
int i = 1;
for(; i <= a12; i++) {
if(i == 1)
a = a31;
else if (i == a2)
a = b;
else if (i == a3)
a = a31;
else if (i == a4)
a = a30;
else if (i == a5)
a = a31;
else if (i == a6)
a = a30;
else if (i == a7)
a = a31;
else if (i == a8)
a = a31;
else if (i == a9)
a = a30;
else if (i == a10)
a = a31;
else if (i == a11)
a = a30;
else
a = a31;

if (timestamp > a * zilesec) {
timestamp -= a * zilesec;
} else {
result.day = timestamp / zilesec + 1;
break;
}
}
result.month = i;



return result;
}



// TODO(aureliu.antonie) Task 4
TDateTimeTZ convertUnixTimestampToDateTimeTZ(unsigned int timestamp, TTimezone *timezones, int timezone_index) {
TDateTimeTZ result;
timestamp += timezones[timezone_index].utc_hour_difference * oresec;

result.date.day = convertUnixTimestampToDate(timestamp).day;
result.date.month = convertUnixTimestampToDate(timestamp).month;
result.date.year = convertUnixTimestampToDate(timestamp).year;
result.time.hour = convertUnixTimestampToTime(timestamp).hour;
result.time.min = convertUnixTimestampToTime(timestamp).min;
result.time.sec = convertUnixTimestampToTime(timestamp).sec;
result.tz = timezones+timezone_index;
return result;
}

// TODO(aureliu.antonie) Task 5
unsigned int convertDateTimeTZToUnixTimestamp(TDateTimeTZ result) {
int timestamp = 0;
int an = a1970;
for(; an < result.date.year; an++) {
if (an % a4 == 0) {
if (an % a100 == 0 && an % a400 != 0) {
// 365 zile
timestamp += a365 * zilesec;
} else {
// 366 zile
timestamp += a366 * zilesec;
}
} else {
// 365 zile
timestamp += a365 * zilesec;
}
}

int b = 0;
if (an % a4 == 0 && !(an % a100 == 0 && an % a400 != 0))
b = a29;
else
b = a28;
int a = 0;
for (int i=1; i < result.date.month; i++) {
if (i == 1)
a = a31;
else if (i == a2)
a = b;
else if (i == a3)
a = a31;
else if (i == a4)
a = a30;
else if (i == a5)
a = a31;
else if (i == a6)
a = a30;
else if (i == a7)
a = a31;
else if (i == a8)
a = a31;
else if (i == a9)
a = a30;
else if (i == a10)
a = a31;
else if ( i == a11)
a = a30;
else
a = a31;
timestamp += a * zilesec;
}
timestamp += (result.date.day - 1)* zilesec;
timestamp += (result.time.hour)* oresec;
timestamp += (result.time.min)* minsec;
timestamp += (result.time.sec);
timestamp -= result.tz->utc_hour_difference * oresec;
return timestamp;
}

// TODO(aureliu.antonie) Task 6
void printDateTimeTZ(TDateTimeTZ datetimetz) {
char s[Nume];
if (datetimetz.date.month == a1)
snprintf(s, sizeof(s), "%s", "ianuarie");
if (datetimetz.date.month == a2)
snprintf(s, sizeof(s), "%s", "februarie");
if (datetimetz.date.month == a3)
snprintf(s, sizeof(s), "%s", "martie");
if (datetimetz.date.month == a4)
snprintf(s, sizeof(s), "%s", "aprilie");
if (datetimetz.date.month == a5)
snprintf(s, sizeof(s), "%s", "mai");
if (datetimetz.date.month == a6)
snprintf(s, sizeof(s), "%s", "iunie");
if (datetimetz.date.month == a7)
snprintf(s, sizeof(s), "%s", "iulie");
if (datetimetz.date.month == a8)
snprintf(s, sizeof(s), "%s", "august");
if (datetimetz.date.month == a9)
snprintf(s, sizeof(s), "%s", "septembrie");
if (datetimetz.date.month == a10)
snprintf(s, sizeof(s), "%s", "octombrie");
if (datetimetz.date.month == a11)
snprintf(s, sizeof(s), "%s", "noiembrie");
if (datetimetz.date.month == a12)
snprintf(s, sizeof(s), "%s", "decembrie");
if (datetimetz.date.day < a10)
printf("0");
printf("%d %s %d, ", datetimetz.date.day, s, datetimetz.date.year);
// datetimetz.time.min,datetimetz.time.sec);
if (datetimetz.time.hour < a10)
printf("0");
printf("%u:", datetimetz.time.hour);
if (datetimetz.time.min < a10)
printf("0");
printf("%u:", datetimetz.time.min);
if (datetimetz.time.sec < a10)
printf("0");
printf("%u ", datetimetz.time.sec);
printf("%s ", datetimetz.tz->name);
printf("(UTC");
if (datetimetz.tz->utc_hour_difference >= 0)
printf("+");
printf("%d)", datetimetz.tz->utc_hour_difference);
}
