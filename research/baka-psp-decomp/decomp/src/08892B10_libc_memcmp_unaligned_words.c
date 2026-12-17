#define CMPB(A,B) {u32 aa=A,bb=B;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
s32 libc_memcmp_unaligned_words(u32 p1,u32 p2,s32 n){
u32 a0,a1,a2,a3,b0,b1,b2,b3,x;s32 shl,shr,r;
shl=8*(p1&3);shr=32-shl;p1&=-4;
switch(n&3){
default:
case 2: a1=((u32*)p1)[0];a2=((u32*)p1)[1];b2=((u32*)p2)[0];p1-=4;p2-=8;n+=2;goto do1;
case 3: a0=((u32*)p1)[0];a1=((u32*)p1)[1];b1=((u32*)p2)[0];p2-=4;n+=1;goto do2;
case 0: a3=((u32*)p1)[0];a0=((u32*)p1)[1];b0=((u32*)p2)[0];p1+=4;goto do3;
case 1: a2=((u32*)p1)[0];a3=((u32*)p1)[1];b3=((u32*)p2)[0];p1+=8;p2+=4;n-=1;
}
do{
a0=((u32*)p1)[0];b0=((u32*)p2)[0];x=(a2<<shl)|(a3>>shr);if(x!=b3)CMPB(x,b3)
do3:
a1=((u32*)p1)[1];b1=((u32*)p2)[1];x=(a3<<shl)|(a0>>shr);if(x!=b0)CMPB(x,b0)
do2:
a2=((u32*)p1)[2];b2=((u32*)p2)[2];x=(a0<<shl)|(a1>>shr);if(x!=b1)CMPB(x,b1)
do1:
a3=((u32*)p1)[3];b3=((u32*)p2)[3];x=(a1<<shl)|(a2>>shr);if(x!=b2)CMPB(x,b2)
p1+=16;p2+=16;n-=4;
}while(n!=0);
x=(a2<<shl)|(a3>>shr);r=0;if(x!=b3){u32 aa=x,bb=b3;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);r=l-h;}
return r;}