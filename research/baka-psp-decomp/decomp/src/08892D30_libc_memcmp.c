static __attribute__((noinline)) s32 libc_memcmp_aligned_words(const u32 *p,const u32 *q,s32 n){
s32 rem=n&3;u32 x=*(const volatile u32*)p,y=*q,a,b,c,d; s32 r;
switch(rem){case 0:c=x;d=y;goto B;default:c=x;d=y;p-=2;q-=2;n+=2;goto D;case 3:a=x;b=y;p--;q--;n++;goto C;case 1:a=x;b=y;p++;q++;n--;goto A;}
A:x=p[0];y=q[0];c=x;d=y;if(a!=b){u32 aa=a,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
B:a=p[1];b=q[1];if(x!=y){u32 aa=c,bb=d;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
C:c=p[2];d=q[2];if(a!=b){u32 aa=a,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
D:a=p[3];b=q[3];if(c!=d){u32 aa=c,bb=d;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
p+=4;q+=4;n-=4;if(n)goto A;r=0;if(a!=b){u32 aa=a,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);r=l-h;}return r;}

static __attribute__((noinline)) s32 libc_memcmp_unaligned_words(const u8*src,const u8*bytes,s32 n){
const u32*p=(const u32*)((u32)src&~3),*q=(const u32*)bytes;
s32 sh=((u32)src&3)*8,rsh=32-sh,rem=n&3;
u32 prev=p[0],next=p[1],z=q[0],a,b,c,w,tmp;
switch(rem){case 0:a=next;c=z;p++;goto B;default:a=prev;p--;q-=2;n+=2;goto D;case 3:a=prev;prev=next;b=z;q--;n++;goto C;case 1:a=prev;prev=next;b=z;p+=2;q++;n--;w=(a<<sh)|(prev>>rsh);goto A;}
A:a=p[0];z=q[0];c=z;if(w!=b){u32 aa=w,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
B:next=p[1];tmp=z;b=q[1];w=(prev<<sh)|(a>>rsh);prev=next;if(w!=tmp){u32 aa=w,bb=c;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
C:tmp=next;next=p[2];a=(a<<sh)|(tmp>>rsh);z=q[2];if(a!=b){u32 aa=a,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
D:a=prev;prev=p[3];a=(a<<sh)|(next>>rsh);b=q[3];if(a!=z){u32 aa=a,bb=z;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}
p+=4;q+=4;n-=4;w=(next<<sh)|(prev>>rsh);if(n)goto A;
if(w!=b){u32 aa=w,bb=b;const u8*s=(const u8*)&aa,*t=(const u8*)&bb;u8 l,h;do{l=*s++;h=*t++;}while(l==h);return l-h;}return 0;}
s32 libc_memcmp(const u32 *aa,const u32 *bb,u32 n){const u8*a=(const u8*)aa,*b=(const u8*)bb;s32 r;if(n>=16){if((u32)b&3){do{r=*a++-*b++;if(r)goto done;--n;}while((u32)b&3);}{s32 v;if(!((u32)a&3))v=libc_memcmp_aligned_words((const u32*)a,(const u32*)b,n>>2);else v=libc_memcmp_unaligned_words(a,b,n>>2);if(v)return v;}a+=n&~3;b+=n&~3;n&=3;}if(n){do{r=*a++-*b++;if(r)goto done;}while(--n);}return 0;done:return r;}