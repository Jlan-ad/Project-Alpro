#include <stdio.h>
#include <time.h>

struct Tanggal {
    int d;
    int m;
    int y;
};

int ValidatingNumber(int a){
    do{
        scanf("%d",&a);
        if(a<1){
            printf("masukan angka yang valid");
        }
    }while(a<1);
    return a;
}

int tanggalValid(int d, int m, int y) {
    if (y < 26 || y > 99)return 0;
    struct tm t = {0};
    t.tm_mday = d;
    t.tm_mon  = m ;
    t.tm_year = y +100 ;
    t.tm_hour = 12;
    mktime(&t);
    return t.tm_mday == d && t.tm_mon == m  && t.tm_year == y +100; ;
}

void inputTanggal(int *d, int *m, int *y) {
    int ok = 0;

    while (!ok) {
  
        printf("Tanggal (dd mm yy): ");
        ok = scanf("%d %d %d", d, m, y) == 3;   
        scanf("%*[^\n]");      
        scanf("%*c");     
      
        ok = ok && tanggalValid(*d, *m, *y);
        if (!ok) printf("Tanggal tidak valid, ulangi.\n");
    }
}

int main (){
    struct tm tgl = {0};
    struct Tanggal a;
    inputTanggal(&a.d, &a.m, &a.y);
    printf("Tanggal yang dimasukkan: %02d-%02d-%04d\n", a.d, a.m, a.y+2000);

    return 0;
}