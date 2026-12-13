#include <iostream>
#include <cstdint>
#include <cstring>
#include <algorithm>
using namespace std;
uint64_t ktmp=0,k=0,k3=1;
//uint64_t kw=0,nodes=0;

uint32_t ROWS,mask;

uint32_t mask_odd = (1u<<22)/3;
uint32_t mask_even= (1u<<21)/3 ;
uint8_t rn[21]={0};
struct col{uint32_t a,b,w;};
col buff [176748];

uint8_t hist[2097151];





uint64_t mkrev(uint64_t s){
   uint64_t reve=0;
for (uint64_t c1=0;c1<21;c1++){
         if((1u<<c1)&s){
      reve|=1u<<(21-1-c1);
    }
}

return reve;
}

void solve_w     (uint32_t row,  uint32_t cols,
                  uint32_t diag1,uint32_t diag2)
{//nodes++;
        if (row == ROWS){

hist[((~cols)&2097151)]++;

return;
 }

 if (rn[row]&1){mask=mask_odd;}else{mask=mask_even;}

    uint32_t free = ~(cols | diag1 | diag2 ) & mask;

    while (free) {
        uint32_t bit = free & -free;free -= bit;

      solve_w( row + 1,
             cols  | bit,
            (diag1 | bit) << (rn[row+1]-rn[row]),
            (diag2 | bit) >> (rn[row+1]-rn[row])
);        }
}

void solve_b     (uint32_t row,  uint32_t cols,
                  uint32_t diag1,uint32_t diag2)
{//nodes++;
        if (row == ROWS){
k+=hist[cols];
return;
 }
 if (rn[row]&1){mask=mask_even;}else{mask=mask_odd;}
    uint32_t free = ~(cols | diag1 | diag2 ) & mask;


    while (free) {
        uint32_t bit = free & -free;free -= bit;
      solve_b( row + 1,
             cols  | bit,
            (diag1 | bit) << (rn[row+1]-rn[row]),
            (diag2 | bit) >> (rn[row+1]-rn[row])
);        }
}
void mkrn(uint32_t x){
int32_t c2=0;
for (int c1=0;c1<21;c1++){
  if ((1u<<c1)&x){
   rn[c2]=c1;
   c2++;
  }}

}
uint64_t bits(uint64_t s){
uint64_t b=0;
for (uint64_t i=0;i<21;i++){
    if (s&1){
        b++;
    }
    s>>=1;
}
return b ;}
uint32_t shiftr(uint32_t s){

    while (!(s&3)) {
    s>>=2;

    }

    return s;
}
int main()
{
uint32_t  nx,c1,c2,u,y,w,x,rev,i;

uint32_t qnum[10][3]={
3,1572864,1,
15,1966080,2,
63,2064384,3,
255,2088960,4,
1023,2095104,5,
4095,2096640,6,
16383,2097024,7,
65535,2097120,8,
262143,2097144,9,
1048575,2097150,10,

};

for (nx=0;nx<10;nx++){
u=0;y=0;w=0;
x=qnum[nx][0];
while (x<=qnum[nx][1]){

c2=0;rev=0;
for (c1=0;c1<21;c1++){
   if (((1u<<c1)&x)& mask_odd){c2++;}
       if((1u<<c1)&x){
       rev|=1u<<(21-1-c1);
    }
}

/////////////////////
if (c2==qnum[nx][2]){
//////////////


if (shiftr(x)>shiftr(rev)){

buff[k3].a=shiftr(x);
buff[k3].b=(~x&(2097151));
buff[k3].w=2;
k3++;

}else if (shiftr(x)==shiftr(rev)){


buff[k3].a=shiftr(x);
buff[k3].b=(~x&(2097151));
buff[k3].w=1;
k3++;

}


}// if odd


////---------------------------
u = x & -x;
y = x + u ;
if (y==0){return 0;}
w = y ^ x;
w = (w >> 2) / u ;
x = y | w;

}////while

}
cout << (k3-1) <<endl;
    sort(buff, buff + k3, [](const col& x, const col& y){
        return x.a < y.a;
    });

for (i=1;i<=k3;i++){
   if (!(buff[i].a==buff[i-1].a)){
  ROWS=bits(buff[i].a);
  memset(hist,0,2097151);
  mkrn(buff[i].a);
  solve_w(0,0,0,0);

//kw++;
 ROWS=21-ROWS;

   }

 mkrn(buff[i].b);

 solve_b(0,0,0,0);



ktmp+=(k*buff[i].w);
k=0;

}
//cout << (k3-1) <<endl;
//cout << kw  <<endl;
cout << ktmp  <<endl;
//cout << nodes  <<endl;
    return 0;
}






