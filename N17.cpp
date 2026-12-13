#include <iostream>
#include <cstdint>
#include <cstring>
#include <bitset>
#include <algorithm>
using namespace std;
uint64_t ktmp=0,k=0,k3=1;
uint64_t kw=0,nodes=0;

uint32_t ROWS,mask;

uint32_t mask_odd = (1u<<18)/3;//87381
uint32_t mask_even= (1u<<17)/3 ;//43690
uint8_t rn[17]={0};
struct col{uint32_t a,b,w;};
col buff [12260]={0};

uint8_t hist[131071]={0};//131071

uint64_t mkrev(uint64_t s){
   uint64_t reve=0;
for (uint64_t c1=0;c1<17;c1++){
         if((1u<<c1)&s){
      reve|=1u<<(17-1-c1);
    }
}

return reve;
}

void solve_w     (uint32_t row,  uint32_t cols,
                  uint32_t diag1,uint32_t diag2)
{nodes++;
        if (row == ROWS){
hist[((~cols)&131071)]++;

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
{nodes++;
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
for (int c1=0;c1<17;c1++){
  if ((1u<<c1)&x){
   rn[c2]=c1;
   c2++;
  }}

}
uint64_t bits(uint64_t s){
uint64_t b=0;
for (uint64_t i=0;i<17;i++){
    if (s&1){
        b++;
    }
    s>>=1;
}
return b ;}
uint32_t shiftr2(uint32_t s){

    while (!(s&3)) {
    s>>=2;

    }

    return s;
}
uint32_t shiftr1(uint32_t s){

    while (!(s&1)) {
    s>>=1;

    }

    return s;
}
int main()
{
uint32_t  nx,c1,c2,u,y,w,x,rev,i;
uint32_t xtmp1=0,xtmp2=0;
uint32_t qnum[8][3]={
3,98304,1,
15,122880,2,
63,129024,3,
255,130560,4,
1023,130944,5,
4095,131040,6,
16383,131064,7,
65535,131070,8,


};
/*
1,256,1,
7,448,2,
31,496,3,
127,508,4,
*/
for (nx=0;nx<8;nx++){
u=0;y=0;w=0;
x=qnum[nx][0];
while (x<=qnum[nx][1]){

c2=0;rev=0;
for (c1=0;c1<17;c1++){
   if (((1u<<c1)&x)& mask_odd){c2++;}
       if((1u<<c1)&x){
       rev|=1u<<(17-1-c1);
    }
}

/////////////////////
if (c2==qnum[nx][2]){
//////////////


if (shiftr1(x)==shiftr1(rev)){
if (x<rev){
buff[k3].a=shiftr2(x);
buff[k3].b=(~x&(131071));
buff[k3].w=2;
k3++;

}

if (x==rev){
buff[k3].a=shiftr2(x);
buff[k3].b=(~x&(131071));
buff[k3].w=1;
k3++;

}



}else{

if (x<rev){
buff[k3].a=shiftr2(x);
buff[k3].b=(~x&(131071));
buff[k3].w=2;
k3++;

}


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
//cout << k3 <<endl;
    sort(buff, buff + k3, [](const col& x, const col& y){
        return x.a < y.a;
    });

for ( i=1;i<=k3;i++){
   if (!(buff[i].a==buff[i-1].a)){
  ROWS=bits(buff[i].a);
  memset(hist,0,131071);
  mkrn(buff[i].a);
  solve_w(0,0,0,0);

kw++;
 ROWS=17-ROWS;

   }

 mkrn(buff[i].b);

 solve_b(0,0,0,0);



ktmp+=(k*buff[i].w);
k=0;

}
cout << (k3-1) <<endl;
cout << kw  <<endl;
cout << ktmp  <<endl;
cout << nodes  <<endl;
    return 0;
}





