#include <stdio.h>
#include <stdlib.h>
#include "timelib.h"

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
#define a14 14
#define a19 19
#define a23 23
#define a29 29
#define a31 31
#define a32 32
#define a480 480
#define a512 512
#define a1970 1970
#define a32256 32256
#define a50005 50005

struct data {
unsigned int zi, luna, an;
};

void swap(struct data *x, struct data *y) {
struct data c = *x;
*x = *y;
*y = c;
}


int main() {
    // TODO(aureliu.antonie) Task 7 & 8
struct data v[a50005];
int task = 0;
scanf("%d", &task);
if (task == a7) {
unsigned int n = 0;
scanf("%d", &n);
for (int i = 0; i < n; i++) {
unsigned int x = 0;
scanf("%d", &x);
v[i].zi = x&a31;
v[i].luna = (x&a480) / a32;
v[i].an =  (x&a32256) / a512;
}
for (unsigned int i = 0; i < n; i++) {
for (unsigned int j = i+1; j < n; j++) {
if (v[i].an > v[j].an) {
swap(&v[i], &v[j]);
} else if (v[i].an == v[j].an) {
if (v[i].luna > v[j].luna) {
swap(&v[i], &v[j]);} else if (v[i].luna == v[j].luna) {
if (v[i].zi > v[j].zi) {
swap(&v[i], &v[j]);
}
}
}
}
}
for (unsigned int i=0; i < n; i++) {
printf("%d ", v[i].zi);
if (v[i].luna == a1)
printf("ianuarie ");
if (v[i].luna == a2)
printf("februarie ");
if (v[i].luna == a3)
printf("martie ");
if (v[i].luna == a4)
printf("aprilie ");
if (v[i].luna == a5)
printf("mai ");
if (v[i].luna == a6)
printf("iunie ");
if (v[i].luna == a7)
printf("iulie ");
if (v[i].luna == a8)
printf("august ");
if (v[i].luna == a9)
printf("septembrie ");
if (v[i].luna == a10)
printf("octombrie ");
if (v[i].luna == a11)
printf("noiembrie ");
if (v[i].luna == a12)
printf("decembrie ");

printf("%d\n", a1970+v[i].an);
}
} else {
unsigned int n = 0;
scanf("%d", &n);
unsigned int r[a50005];
unsigned int mark[a50005], mark2[a50005];
unsigned int numarint = 0;
unsigned int x = 0;
unsigned int nr = 1;
unsigned int j = 0;
unsigned int i = 0;
scanf("%u", &x);
r[numarint++] = x;
while(nr <= n * 3) {
if (j == a4 || j == a8 || j == a14 || j == a19 || j == a23 || j == a29) {
nr++;
}
if (i == a31 && nr <= n * 3) {
scanf("%u", &x);
r[numarint++] = x;
i = -1;
}
if (j == a29 && nr <= n * 3) {
j = -1;
}
i++;
j++;
}


scanf("%u", &x);
i = 0;
j = 0;
unsigned int numarint2 = numarint;
numarint = 0;
while (i < numarint2) {
unsigned int bitcontrol = ((x >> j) & 1);
unsigned int suma = 0;
for (int k=0; k < a32; k++) {
suma += ((r[numarint] >> k) & 1);
}
suma = suma % 2;
if (suma != bitcontrol) {
mark[numarint] = 1;
}

if ((i + 1) % a32 == 0) {
j = -1;
scanf("%u", &x);
}
i++;
j++;
numarint++;
}

x = 0;
unsigned int power2 = 1;
unsigned int suma = 0;
nr = 1;
j = 0;
i = 0;
numarint = 0;
x = r[numarint++];
while (nr <= n * 3) {
suma += ((x >> i) & 1) * power2;
power2 *= 2;
if (mark[numarint-1] == 1) {
mark2[(nr-1)/3] = -1;
}
if (j == a4 || j == a8 || j == a14 || j == a19 || j == a23 || j == a29) {
if (nr % 3 == 1)
v[(nr-1)/3].zi = suma;
else if (nr % 3 == 2)
v[(nr-1)/3].luna = suma;
else
v[(nr-1)/3].an = suma+a1970;
suma = 0;
power2 = 1;
nr++;
}
if (i == a31 && nr <= n * 3) {
x = r[numarint++];
i = -1;
}
if (j == a29 && nr <= n * 3) {
j = -1;
}
i++;
j++;
}
int p = 0;
for(int i = 0; i < n; i++) {
if(mark2[p] == -1) {
for(int j = i; j < n-1; j++) {
v[j] = v[j+1];
}
n--;
i--;
}
p++;
}
for (int i = 0; i < n; i++) {
for (int j = i+1; j < n; j++) {
if (v[i].an > v[j].an) {
swap(&v[i], &v[j]);
} else if (v[i].an == v[j].an) {
if (v[i].luna > v[j].luna) {
swap(&v[i], &v[j]);} else if (v[i].luna == v[j].luna) {
if (v[i].zi > v[j].zi) {
swap(&v[i], &v[j]);
}
}
}
}
}
for (int i=0; i < n; i++) {
printf("%d ", v[i].zi);
if (v[i].luna == a1)
printf("ianuarie ");
if (v[i].luna == a2)
printf("februarie ");
if (v[i].luna == a3)
printf("martie ");
if (v[i].luna == a4)
printf("aprilie ");
if (v[i].luna == a5)
printf("mai ");
if (v[i].luna == a6)
printf("iunie ");
if (v[i].luna == a7)
printf("iulie ");
if (v[i].luna == a8)
printf("august ");
if (v[i].luna == a9)
printf("septembrie ");
if (v[i].luna == a10)
printf("octombrie ");
if (v[i].luna == a11)
printf("noiembrie ");
if (v[i].luna == a12)
printf("decembrie ");
printf("%d\n", v[i].an);
}
}
    return 0;
}
