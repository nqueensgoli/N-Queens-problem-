#include <iostream>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <algorithm>

using namespace std;

uint64_t k=0,nodes=0,k3=0;

uint32_t ROWS,mask,sh;

uint32_t mask_odd = 87381;//fard349525
uint32_t mask_even= 174762;//zoj 699050

uint8_t rn[18]={0};
struct col{uint32_t a,b,sh1,w;};
col buff [12282*4]={0};
 uint8_t hist[262143]={0};
 struct tmp{uint32_t x1,y1;};
tmp bufftmp[4*2];
uint32_t shiftr(uint32_t s){
    sh=0;
    while (!(s&1)) {
    s>>=1;
    sh++;
    }
    sh&=1;
    return s;
}
uint32_t mkrev(uint32_t s){
   uint32_t reve=0;
for (int c1=0;c1<18;c1++){
         if((1u<<c1)&s){
      reve|=1u<<(18-1-c1);
    }
}

return reve;
}


uint32_t bits(uint32_t s){
uint32_t b=0;
for (int i=0;i<18;i++){
    if (s&1){
        b++;
    }
    s>>=1;
}
return b ;}

void solve_w     (uint32_t row,  uint32_t cols,
                  uint32_t diag1,uint32_t diag2)
{nodes++;
        if (row == ROWS){
hist[((~cols)&262143)]++;
return;
 }


    uint32_t free = ~(cols | diag1 | diag2 ) &
     (mask_odd<<(rn[row]&1));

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
 if (rn[row]&1){mask=mask_odd;}else{mask=mask_even;}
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
for (int c1=0;c1<18;c1++){
  if ((1u<<c1)&x){
   rn[c2]=c1;
   c2++;
  }}

}

int main()
{
uint32_t  nx,c1,c2,u,y,w,x,c2buff=1,chist,i;
uint32_t xtmp=0;
uint64_t ktmp=0;

uint32_t qnum[8][3]={
65535,262140,8,
16383,262128,7,
4095,262080,6,
1023,261888,5,
255,261120,4,
63,258048,3,
15,245760,2,
3,196608,1,

};
for (nx=0;nx<8;nx++){
u=0;y=0;w=0;
x=qnum[nx][0];
while (x<=qnum[nx][1]){

c2=0;
for (c1=0;c1<18;c1++){
   if (((1u<<c1)&x)& mask_odd){c2++;}
}
if ((c2==qnum[nx][2])){


if (x<=mkrev(x)){
if (x<=~x&(262143)){
if (x<=mkrev(~x&(262143))){


 bufftmp[0].x1=x;
// bufftmp[1].x1=~x&(262143);
 bufftmp[1].x1=mkrev(x);
// bufftmp[3].x1=mkrev(~x&(262143));
 bufftmp[0].y1=shiftr(bufftmp[0].x1);
 bufftmp[1].y1=shiftr(bufftmp[1].x1);
// bufftmp[2].y1=shiftr(bufftmp[2].x1);
// bufftmp[3].y1=shiftr(bufftmp[3].x1);

     sort(bufftmp, bufftmp + 2, [](const tmp& x, const tmp& y){
        return x.y1 < y.y1;
    });
 buff[c2buff].a=shiftr(bufftmp[1].x1);
c1=sh;
buff[c2buff].b=shiftr((~bufftmp[1].x1)&262143);
c1+=sh;
buff[c2buff].sh1=c1;

if ((x==mkrev(x))|| (x==mkrev(~x&(262143)))){

buff[c2buff].w=1;
}else{
buff[c2buff].w=2;
}

c2buff++;

}
}


}





}
u = x & -x;
y = x + u ;
if (y==0){return 0;}
w = y ^ x;
w = (w >> 2) / u ;
x = y | w;

}

  k=0;
}


    sort(buff, buff + c2buff, [](const col& x, const col& y){
        return x.a < y.a;
    });
 // cout << c2buff <<endl;
k=0;

for (i=1;i<=c2buff;i++){

        if (!(buff[i].a==buff[i-1].a)){
 memset(hist,0,262143);
  xtmp=buff[i].a;
  ROWS=bits(xtmp);
  mkrn(xtmp);
  solve_w(0,0,0,0);
  k3++;
}


 ROWS=bits(buff[i].b);
 xtmp=buff[i].b;
 mkrn(xtmp);
 if (buff[i].sh1){
    swap(mask_even,mask_odd);
    solve_b(0,0,0,0);
    swap(mask_even,mask_odd);
 }else{
    solve_b(0,0,0,0);

 }


k=k*buff[i].w;

ktmp+=k;
k=0;


}

  cout <<"c2buff    " <<c2buff-1 <<endl;
  cout << "k    "<<(ktmp*2)  <<endl;
  cout << "nodes    "<<(nodes)  <<endl;
  cout << "w    "<<(k3)  <<endl;
    return 0;
}








