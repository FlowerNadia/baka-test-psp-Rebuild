extern const s8 D_08955E70[];
u32 libc_strtoul_r(s32*err,const s8*str,const s8**end,u32 base){
const s8 *s=str;
s32 c,neg=0,any,cutlim;
u32 acc,cutoff;
do{c=*s++;}while(*(D_08955E70+1+c)&8);
if(c=='-'){neg=1;c=*s++;}else if(c=='+')c=*s++;
if((base==0||base==16)&&c=='0'&&(*s=='x'||*s=='X')){c=s[1];s+=2;base=16;}
if(base==0)base=c=='0'?8:10;
cutoff=~0U/base;cutlim=~0U%base;acc=0;any=0;
for(;;c=*s++){
if(*(D_08955E70+1+c)&4)c-='0';
else if(*(D_08955E70+1+c)&3)c-= (*(D_08955E70+1+c)&1)?'A'-10:'a'-10;
else break;
if(c>=(s32)base)break;
if(any<0||acc>cutoff||(acc==cutoff&&c>cutlim))any=-1;
else{any=1;acc=acc*base+c;}
}
if(any<0){acc=~0U;*err=34;}else if(neg)acc=-acc;
if(end)*end=any?s-1:str;
return acc;
}