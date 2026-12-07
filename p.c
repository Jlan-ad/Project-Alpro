#include <stdio.h>
#include <time.h>

struct Tanggal {
    int d, m, y;
};

struct Data {
    int jumlah;
    char nama[100];
    int d[7], m[7], y[7];
    struct gadged {
        int banyakGadged;
        int lamaPenggunaanGadged[7][10];
    };
};
int inputWaktuPenggunaan(int a,int b,int c,char d[] ){
    printf("Masukan lama penggunaan gadged %s (sec, minute, hour(\"hanya angka\")):",d);
    do{
        scanf("%d %d %d",&a,&b,&c);
        bersih();
        if(a<1 || b<1 || c<1){
            printf("Input angka tidak valid");
        }
    }while(a<1 || b<1 || c<1);
    return a, return b, return c;
}
int main(){
    struct Tanggal a;
    struct Data a;
    inputWaktuPenggunaan(a.lamaPenggunaanGadged);
}