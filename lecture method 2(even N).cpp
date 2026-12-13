#include <iostream>
#include <cstdint>
#include <cstring>
#include <algorithm>

using namespace std;


struct col{uint32_t a,b,shift_parity1,w;};
col buff [16383*4]={0};//col buff for n=18 [12282]//n=20 [46507]
//n=22 [176869]

uint32_t N = 8,
      mask = (1ull<<N)-1,
  buff_inx = 1,
ROWS,
shift_parity,
nodes=0,
white_pattern=0;

 uint64_t k = 0,
 color_mask= 0xAAAAAAAAAAAAAAAA,
 mask_odd = (mask & color_mask)>>1;

 uint8_t rn[64]={0};

 uint8_t* hist=new uint8_t[(mask)];

 struct tmp{uint32_t x1,y1;};
tmp bufftmp[4*2];


uint32_t shiftr(uint32_t s){
    shift_parity=0;
    while (!(s&1)) {
    s>>=1;
    shift_parity++;
    }
    shift_parity&=1;
    return s;
}
uint32_t mkrev(uint32_t s){
   uint32_t reve=0;
for (uint32_t c1=0;c1<N;c1++){
         if((1u<<c1)&s){
      reve|=1u<<(N-1-c1);
    }
}

return reve;
}


uint32_t bits(uint32_t s){
uint32_t b=0;
for (uint32_t i=0;i<N;i++){
    if (s&1){
        b++;
    }
    s>>=1;
}
return b ;}

void solve_w     (uint32_t row,  uint32_t cols,
                  uint32_t diag1,uint64_t diag2)
{
    if (row == ROWS){
            hist[((~cols)&mask)]++;
    return;
    }


    uint32_t free = ~(cols | diag1 | diag2 ) & mask;

    while (free) {
        uint32_t bit = free & -free;free -= bit;

      solve_w( row + 1,
             cols  | bit,
            (diag1 | bit) << (rn[row]),
            (diag2 | bit) >> (rn[row])
);        }
}

void solve_b     (uint32_t row,  uint32_t cols,
                  uint32_t diag1,uint64_t diag2)
{
      if (row == ROWS){
            k+=hist[cols];
      return;
         }

    uint32_t free = ~(cols | diag1 | diag2 ) & mask;

    while (free) {
        uint32_t bit = free & -free;free -= bit;
      solve_b( row + 1,
             cols  | bit,
            (diag1 | bit) << (rn[row]),
            (diag2 | bit) >> (rn[row])
);        }
}
void mkrn(uint32_t x){
uint32_t c2=0;
for (uint32_t c1=0;c1<N;c1++){
  if ((1u<<c1)&x){
   rn[c2]=c1;
   c2++;
  }}
for (uint32_t c3=0;c3<N-1;c3++){
    rn[c3]=rn[c3+1]-rn[c3];
}
}
void chose(uint32_t x){
    uint32_t c1=0;
            uint32_t ar=mkrev(x);
            uint32_t br=mkrev((~x)&mask);
 bufftmp[0]={x,shiftr(x)};
 bufftmp[1]={(~x)&mask,shiftr((~x)&mask)};
 bufftmp[2]={ar,shiftr(ar)};
 bufftmp[3]={br,shiftr(br)};


     sort(bufftmp, bufftmp + 4, [](const tmp& x, const tmp& y){
        return x.y1 < y.y1;
    });

 buff[buff_inx].a=shiftr(bufftmp[1].x1);
c1=shift_parity;
buff[buff_inx].b=shiftr((~bufftmp[1].x1)&mask);
c1+=shift_parity;
buff[buff_inx].shift_parity1=c1;
  buff_inx++;

}
int main()
{
uint32_t  nx,c1,c2,u,y,w,x,i;
uint64_t ktmp=0;
uint32_t qnum[3];

qnum[1]=1u<<N;
for (nx=2;nx<N;nx+=2){
qnum[0]=(1u<<nx)-1;
qnum[2]=bits(qnum[0])/2;
u=0;y=0;w=0;
x=qnum[0];
while (x<=qnum[1]){

c2=0;
for (c1=0;c1<N;c1++){
   if (((1u<<c1)&x)& mask_odd){c2++;}
}
if ((c2==qnum[2])){//parity
//if (!(x&1ull<<(N-1))){// fix black =  compliment =1color
if (x<(~x&mask)){//compliment = fix black =1color

if ((x<mkrev(x))&&((x<mkrev((~x)&mask)))){
    buff[buff_inx].w=2;
chose(x);
}else{
 if ((x==mkrev(x))||((x==mkrev((~x)&mask)))){
 if ((x<mkrev(x))||((x<mkrev((~x)&mask)))){

buff[buff_inx].w=1;
chose(x);



    }}}

}
}

u = x & -x;
y = x + u ;
if (y==0){return 0;}
w = y ^ x;
w = (w >> 2) / u ;
x = y | w;
////

}////while



}//  nx

    sort(buff, buff + buff_inx, [](const col& x, const col& y){
        return x.a < y.a;
    });
k=0;


for (i=1;i<buff_inx;i++){

        if (!(buff[i].a==buff[i-1].a)){
 memset(hist,0,(mask));
  ROWS=bits(buff[i].a);
  mkrn(buff[i].a);
  solve_w(0,0,0,color_mask);
}


 ROWS=bits(buff[i].b);
 mkrn(buff[i].b);
 if (buff[i].shift_parity1){
    solve_b(0,0,0,color_mask);

 }else{
    solve_b(0,0,0,color_mask>>1);
 }


k=k*buff[i].w;

ktmp+=k;
k=0;


}

  cout << (ktmp*2)  <<endl;
    return 0;
}




