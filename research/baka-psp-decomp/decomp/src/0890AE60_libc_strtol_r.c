extern s8 D_08955E70[]; extern s32 D_7FFFFFFF;
s32 libc_strtol_r(s32 *err,s8 *nptr,s8 **endptr,u32 base) {
 s32 any; u32 acc; register s8 *s=nptr; s32 neg=0;  register s32 c; u32 cutoff; s32 cutlim; s32 flags;
 do {c=*s++;} while((D_08955E70+1)[c]&8);
 if(c=='-') { neg=1;c=*s++; } else if(c=='+') c=*s++;
 if((base==0||base==16)&&c=='0'&&(*s=='x'||*s=='X')) {c=s[1];s+=2;base=16;}
 flags=(D_08955E70+1)[c];
 if(base==0) base=c=='0'?8:10;
 cutoff=(u32)&D_7FFFFFFF; if(neg) cutoff=0x80000000U;
 cutlim=cutoff%base;cutoff=cutoff/base;
 acc=0;any=0;
 for(;;c=*s++,flags=(D_08955E70+1)[c]) {
 if(flags&4) c-='0';
 else if(flags&3) c-= (flags&1)?'A'-10:'a'-10;
 else break;
 if(c>=(s32)base) break;
 if(any<0||acc>cutoff||(acc==cutoff&&c>cutlim)) any=-1;
 else {any=1;acc=acc*base+c;}
 }
 if(any<0) {if(neg) acc=0x80000000U; else acc=0x7fffffffU; *err=34;}
 else if(neg) acc=-acc;
 if(endptr) *endptr=any?s-1:nptr;
 return acc;
}