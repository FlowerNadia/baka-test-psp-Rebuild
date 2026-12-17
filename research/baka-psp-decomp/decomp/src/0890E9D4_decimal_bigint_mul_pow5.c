s32 *decimal_bigint_free(void *,s32 *); s32 *decimal_bigint_mul_add(void *,s32 *,s32,s32); s32 *decimal_bigint_from_word(void *,s32); s32 *decimal_bigint_multiply(void *,s32 *,s32 *); extern s32 D_08956450;
s32 *decimal_bigint_mul_pow5(void *arg0,s32 *arg1,s32 arg2) {
s32 *t,*t2,*p,*q; s32 n,r,b,k;
r=arg2&3;
if(r) arg1=decimal_bigint_mul_add(arg0,arg1,((s32 *)((u32)(r*4)+(u32)&D_08956450))[-1],0);
arg2>>=2;
if(arg2){p=*(s32 **)((char *)arg0+0x48);
if(!p){t=decimal_bigint_from_word(arg0,0x271);*(s32 **)((char *)arg0+0x48)=t;p=t;*p=0;}
loop:
if(arg2&1){decimal_bigint_multiply(arg0,arg1,p);arg1=decimal_bigint_free(arg0,arg1);}
if(arg2>>=1){q=(s32 *)*p;if(!q){t2=decimal_bigint_multiply(arg0,p,p);*p=(s32)t2;q=t2;*q=0;}p=q;goto loop;}
}return arg1;}