#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "timelib.h"
#define A5 5
#define A15 15
#define constmin 2100000000
#define oresec 3600
#define nrorezi 24
struct data{
int an, luna, zi, ora, nrore;
};

struct pp {
char timezone[A5];
char nume[A15];
struct data tz[A15];
};

void swap(struct pp *a, struct pp *b) {
struct pp temp = *a;
*a = *b;
*b = temp;
}


int main() {
    // TODO(aureliu.antonie) Task 9
struct pp persoane[A15];
char timezone[A5]= {};
char nume[A15] = {};
int dim[A15] = {};
int t = 0;
unsigned int dif = 0;
TTimezone v[A15];
scanf("%d", &t);
// sa nu uit timezone
// ma joc cu functiile
for (int i =1; i <= t; i++) {
scanf("%s", timezone);
scanf("%u", &dif);
snprintf(v[i].name, sizeof(v[i].name), "%s", timezone);
v[i].utc_hour_difference = (signed char) dif;
}
int p = 0;
int k = 0;
int an = 0;
int luna = 0;
int zi = 0;
int ora = 0;
int nrore = 0;
scanf("%d", &p);
for (int i = 1; i <=p ; i++) {
scanf("%s", nume);
scanf("%s", timezone);
snprintf(persoane[i].nume, sizeof(persoane[i].nume), "%s", nume);
snprintf(persoane[i].timezone, sizeof(persoane[i].timezone), "%s", timezone);
scanf("%d", &k);
dim[i] = k;
for (int j = 1; j <= k; j++) {
scanf("%d", &an);
scanf("%d", &luna);
scanf("%d", &zi);
scanf("%d", &ora);
scanf("%d", &nrore);
persoane[i].tz[j].an = an;
persoane[i].tz[j].luna = luna;
persoane[i].tz[j].zi = zi;
persoane[i].tz[j].ora = ora;
persoane[i].tz[j].nrore = nrore;
}
}
for (int i=1; i <= p; i++) {
for (int j=i+1; j <= p; j++) {
if (strcmp(persoane[i].nume, persoane[j].nume) > 0) {
swap(&persoane[i], &persoane[j]);
int temp = dim[i];
dim[i] = dim[j];
dim[j] = temp;
}
}
}


int f = 0;
int durata = 0;
scanf("%d", &f);
scanf("%d", &durata);
TDateTimeTZ r, final, final2;
unsigned int Min = constmin;
int okay = 0;
// nu uit sortare
int fil[A15];
int fil2[A15];
int kk = 0;
int kk2 = 0;
for (int i = 1; i <= p; i++) {
for (int j = 1; j <= dim[i]; j++) {
int indice = 0;
for (int k = 1; k <= t; k++) {
if (strcmp(persoane[i].timezone, v[k].name) == 0) {
indice = k;
break;
}
}
r.date.year = persoane[i].tz[j].an;
r.date.month = persoane[i].tz[j].luna;
r.date.day = persoane[i].tz[j].zi;
r.time.hour = persoane[i].tz[j].ora;
r.time.min = 0;
r.time.sec = 0;
r.tz = & v[indice];
int indice2 = indice;
unsigned int suma = convertDateTimeTZToUnixTimestamp(r);
int numar = 0;
kk = 0;
for (int i2 = 1; i2 <= p; i2++) {
int ok2 = 1;
for (unsigned int k = suma; k <= suma+durata*oresec; k++) {
int ok = 0;
for (int j2 = 1; j2 <= dim[i2]; j2++) {
r.date.year = persoane[i2].tz[j2].an;
r.date.month = persoane[i2].tz[j2].luna;
r.date.day = persoane[i2].tz[j2].zi;
r.time.hour = persoane[i2].tz[j2].ora;
for (int parc = 1; parc <= t; parc++) {
if (strcmp(persoane[i2].timezone, v[parc].name) == 0) {
indice = parc;
break;
}
}
r.tz = & v[indice];
unsigned int suma2 = convertDateTimeTZToUnixTimestamp(r);
if (k >= suma2 && k <= suma2 + oresec*persoane[i2].tz[j2].nrore) {
ok = 1;
break;
}
}
if (ok == 0) {
ok2 = 0;
break;
}
}
if (ok2 == 1) {
numar += ok2;
fil[kk++] = i2;
}
}
if (numar >= f && suma < Min) {
final.date.year = persoane[i].tz[j].an;
final.date.month = persoane[i].tz[j].luna;
final.date.day = persoane[i].tz[j].zi;
final.time.hour = persoane[i].tz[j].ora;
final.time.min = 0;
final.time.sec = 0;
final.tz = & v[indice2];
Min = suma;
okay = 1;
kk2 = kk;
for (int k=0; k < kk ; k++) {
fil2[k] = fil[k];
}
}
}
}
if (okay == 0) {
printf("imposibil");
} else {
int j = 1;
// timezone respectiv
for (int i=0; i < kk2; i++) {
final2 = final;
while (fil2[i] != j) {
printf("%s: invalid\n", persoane[j].nume);
j++;
}
printf("%s: ", persoane[fil2[i]].nume);
int diff = 0;
for (int j=1; j <= t; j++) {
if (strcmp(v[j].name, persoane[fil2[i]].timezone) == 0) {
diff = v[j].utc_hour_difference;
final2.tz = & v[j];
break;
}
}
if (strcmp(persoane[fil2[i]].timezone, "UTC") == 0) {
int o = final2.time.hour;
o -= final.tz->utc_hour_difference;
final2.time.hour = o;
if (o < 0) {
final2.date.day -= 1;
final2.time.hour = nrorezi + o;
}
if (o >= nrorezi) {
final2.date.day += 1;
final2.time.hour = o - nrorezi;
}
printDateTimeTZ(final2);
printf("\n");
} else {
int o = final2.time.hour;
o -= final.tz->utc_hour_difference;
o += diff;
final2.time.hour = o;
if (o < 0) {
final2.date.day -= 1;
final2.time.hour = nrorezi + o;
}
if (o >= nrorezi) {
final2.date.day += 1;
final2.time.hour = o - nrorezi;
}
printDateTimeTZ(final2);
printf("\n");
}
j++;
}
for (; j <= p; j++) {
printf("%s: invalid\n", persoane[j].nume);
}
}
    return 0;
}
