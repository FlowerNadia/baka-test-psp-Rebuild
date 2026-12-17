typedef struct {void*heap;s32 a,b,c,flags;} Owner;
typedef struct {u8 pad[0x30];s32 value;} View;
extern char D_08954E24[],D_08954E44[],D_08954E60[],D_08954E70[],D_08954E7C[],D_08954E98[];
extern Owner *volatile D_08AE7BD0;extern volatile s32 D_08AE7BD4;
extern void cri_report_error(s32,char*),cri_report_error_code(s32,char*,s32),memset(void*,s32,s32),variant_ref_compare_descending(void),qsort(void*,u32,s32,void(*)(void));
extern u32 cri_utf_row_count(void);extern void*cri_utf_alloc(void*,s32,char*,s32,s32);
s32 cri_utf_build_row_index(Owner*o,u32 table,s32 arg){char *err;u32 n,i,t; s32 bytes,off;View *v,*p,*b;u8 *base;void *data;
if(o->heap){off=table*8;t=table<4;if(t){b=(View*)((u8*)o+8);v=(View*)(off+(u32)b);if(v->value!=-1){cri_report_error(0,D_08954E24);return 0;}
base=(u8*)o+12;{union{u64 pair;u8*ptr;}initial;initial.pair=0;initial.ptr=base;p=(View*)(off+(u32)initial.ptr);}t=p->value;if(!t){
n=cri_utf_row_count();bytes=n*4;data=cri_utf_alloc(o->heap,bytes,D_08954E60,4,o->flags);p->value=(s32)data;
if(!__builtin_expect(data!=0,0)){cri_report_error_code(0,D_08954E70,-3);return 0;}else{
memset(data,0,bytes);v->value=arg;i=0;if(n){union{u64 pair;View*ptr;}q;q.pair=0;q.ptr=p;u32 rem=n&3;if(__builtin_expect(n>=2,0))goto dispatch;goto scalar;dispatch:if(rem==0)goto mainloop;if((s32)rem<2)goto scalar;if((s32)rem<3)goto two;((u32*)q.ptr->value)[0]=0;i=1;two:((u32*)q.ptr->value)[i]=i;i++;scalar:{rem=q.ptr->value;u32 ix=i*4;*(u32*)(ix+rem)=i;}i++;rem=i<n;if(rem){mainloop:do{u32 j=i+1,k=i+2,l=i+3;((u32*)q.ptr->value)[i]=i;((u32*)q.ptr->value)[j]=j;((u32*)q.ptr->value)[k]=k;((u32*)q.ptr->value)[l]=l;i+=4;}while(i<n);}}
D_08AE7BD0=o;D_08AE7BD4=arg;qsort((void*)((volatile View*)(off+(u32)base))->value,n,4,variant_ref_compare_descending);return 1;}}
else{cri_report_error(0,D_08954E44);return 0;}
}else {cri_report_error(0,D_08954E7C);return 0;}}else{cri_report_error(0,D_08954E98);return 0;}
}