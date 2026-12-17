typedef s32 (*CmpQS)(const void*,const void*);
#define swapBytesQS(a,b,n,words,mode) do {if((mode)<2){u32 count=(words);s32*y=(s32*)(b),*x=(s32*)(a);do{s32 t=*x,u=*y;*y++=t;*x++=u;}while((s32)--count>0);}else{u32 count=(n);s8*y=(b),*x=(a);do{s8 t=*x,u=*y;*y++=t;*x++=u;}while((s32)--count>0);}}while(0)
#define swapQS(a,b,n,words,mode) do {if((mode)==0){s32 t=*(s32*)(a),u=*(s32*)(b);*(s32*)(b)=t;*(s32*)(a)=u;}else swapBytesQS(a,b,n,words,mode);}while(0)
static inline s8* medQS(s8*a,s8*b,s8*c,CmpQS cmp) {
 return cmp(a,b)<0 ? (cmp(b,c)<0?b:(cmp(a,c)<0?c:a)) : (cmp(b,c)>0?b:(cmp(a,c)<0?a:c));
}
void qsort(s8 *a,u32 n,u32 size,CmpQS cmp) {
 s8 *pa,*pb,*pc,*pd,*pl,*pm,*pn;
 s32 mode,swapped,r; u32 d;
loop:
 mode=2;if((((u32)a%4)|(size%4))==0)mode=size!=4;
 if(n<7) {
 for(pm=a+size;pm<a+(s32)size*(s32)n;pm+=size)
 for(pl=pm;pl>a&&cmp(pl-size,pl)>0;pl-=size) swapQS(pl-size,pl,size,size>>2,mode);
 return;
 }
 pm=a+(n>>1)*size;
 if(n>7) {
 pl=a;pn=a+(n-1)*size;
 if(n>40) {d=(n>>3)*size;pl=medQS(pl,(s8*)(d+(u32)pl),pl+2*d,cmp);pm=medQS(pm-d,pm,(s8*)(d+(u32)pm),cmp);pn=medQS(pn-2*d,pn-d,pn,cmp);}
 pm=medQS(pl,pm,pn,cmp);
 }
 swapQS(pm,a,size,size>>2,mode);
 pa=pb=a+size;pc=pd=a+(n-1)*size;swapped=0;
 for(;;) {
 while(pb<=pc&&(r=cmp(pb,a))<=0) {if(r==0){swapped=1;swapQS(pb,pa,size,size>>2,mode);pa+=size;}pb+=size;}
 while(pb<=pc&&(r=cmp(pc,a))>=0) {if(r==0){swapped=1;swapQS(pd,pc,size,size>>2,mode);pd-=size;}pc-=size;}
 if(pb>pc)break;
 swapQS(pc,pb,size,size>>2,mode);swapped=1;pb+=size;pc-=size;
 }
 if(swapped==0) {
 for(pm=a+size;pm<a+(s32)size*(s32)n;pm+=size)
 for(pl=pm;pl>a&&cmp(pl-size,pl)>0;pl-=size)swapQS(pl-size,pl,size,size>>2,mode);
 return;
 }
 pn=a+(s32)size*(s32)n;
 r=pa-a < pb-pa ? pa-a : pb-pa;
 if(r>0)swapBytesQS(pb-r,a,r,(u32)r>>2,mode);
 r=pd-pc < pn-pd-size ? pd-pc : pn-pd-size;
 if(r>0)swapBytesQS(pn-r,pb,r,(u32)r>>2,mode);
 if((u32)(pb-pa)>size)qsort(a,(pb-pa)/size,size,cmp);
 if((u32)(pd-pc)>size){a=pn-(pd-pc);n=(pd-pc)/size;goto loop;}
}