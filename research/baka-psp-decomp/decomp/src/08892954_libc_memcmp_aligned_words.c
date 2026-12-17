s32 libc_memcmp_aligned_words(const u32 *p,const u32 *q,s32 n){
s32 rem=n&3;u32 x=*(const volatile u32*)p,y=*q,a,b,c,d; s32 r;
switch(rem){case 0:c=x;d=y;goto B;default:c=x;d=y;p-=2;q-=2;n+=2;goto D;case 3:a=x;b=y;p--;q--;n++;goto C;case 1:a=x;b=y;p++;q++;n--;goto A;}
A:x=p[0];y=q[0];c=x;d=y;if(a!=b){u32 aa=a,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
B:a=p[1];b=q[1];if(x!=y){u32 aa=c,bb=d;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
C:c=p[2];d=q[2];if(a!=b){u32 aa=a,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
D:a=p[3];b=q[3];if(c!=d){u32 aa=c,bb=d;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
p+=4;q+=4;n-=4;if(n)goto A;r=0;if(a!=b){u32 aa=a,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);r=l-h;}return r;}