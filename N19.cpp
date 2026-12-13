#include <iostream>
#include <cstdint>
#include <cstring>
#include <bitset>
#include <algorithm>
using namespace std;
uint64_t ktmp=0,k=0,k3=1;
uint64_t kw=0,nodes=0;

uint32_t ROWS,mask;

uint32_t mask_odd = (1u<<20)/3;//87381
uint32_t mask_even= (1u<<19)/3 ;//43690
uint8_t rn[19]={0};
struct col{uint32_t a,b,w;};
col buff [46400]={0};

uint8_t hist[524287]={0};//524287





uint64_t mkrev(uint64_t s){
   uint64_t reve=0;
for (uint64_t c1=0;c1<19;c1++){
         if((1u<<c1)&s){
      reve|=1u<<(19-1-c1);
    }
}

return reve;
}

void solve_w     (uint32_t row,  uint32_t cols,
                  uint32_t diag1,uint32_t diag2)
{//nodes++;
        if (row == ROWS){

hist[((~cols)&524287)]++;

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
for (int c1=0;c1<19;c1++){
  if ((1u<<c1)&x){
   rn[c2]=c1;
   c2++;
  }}

}
uint64_t bits(uint64_t s){
uint64_t b=0;
for (uint64_t i=0;i<19;i++){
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
uint32_t  nx,c1,c2,u,y,w,x,rev,i,x2,x3;
uint32_t xtmp1=0,xtmp2=0;
uint32_t qnum[9][3]={
3,393216,1,
15,491520,2,
63,516096,3,
255,522240,4,
1023,523776,5,
4095,524160,6,
16383,524256,7,
65535,524280,8,
262143,524286,9,

};

for (nx=0;nx<9;nx++){
u=0;y=0;w=0;
x=qnum[nx][0];
while (x<=qnum[nx][1]){

c2=0;rev=0;
for (c1=0;c1<19;c1++){
   if (((1u<<c1)&x)& mask_odd){c2++;}
       if((1u<<c1)&x){
       rev|=1u<<(19-1-c1);
    }
}

/////////////////////
if (c2==qnum[nx][2]){
//////////////


if (shiftr(x)>shiftr(rev)){

buff[k3].a=shiftr(x);
buff[k3].b=(~x&(524287));
buff[k3].w=2;
k3++;

}else if (shiftr(x)==shiftr(rev)){


buff[k3].a=shiftr(x);
buff[k3].b=(~x&(524287));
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
  memset(hist,0,524287);
  mkrn(buff[i].a);
  solve_w(0,0,0,0);

//kw++;
 ROWS=19-ROWS;

   }

 mkrn(buff[i].b);

 solve_b(0,0,0,0);



ktmp+=(k*buff[i].w);
k=0;

}

//cout << kw  <<endl;
cout << ktmp  <<endl;
//cout << nodes  <<endl;
    return 0;
}






