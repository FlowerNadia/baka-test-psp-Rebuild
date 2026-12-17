typedef struct LoadRequest {void*name;s32 kind;s32 value8;s32 state;s32 x10,x14,x18,x1c,x20;char pad24[12];s64 offset;s32 size;char pad3c[8];s32 x44,x48,capacity,x50;s8 b54,b55,mode,b57,b58,b59,b5a;} LoadRequest;
extern char D_08953C54[],D_08953CA4[],D_08953CD8[];extern void cri_report_error(s32,char*);
typedef union {s64 offset;struct{s32 kind,mode;}s;} OffsetChoice;
s32 cri_read_job_configure(volatile LoadRequest*p,void*name,s32 kind,s32 mode,s32 b58,s32 x1c,s32 b59,s32 value8,volatile s32 x20,volatile s32 b55,OffsetChoice offset,s32 size,volatile s32 x50,s32 capacity){
s32 current=p->state;if(((current!=0)&(current!=6))&&current!=7){cri_report_error(0,D_08953C54);return -1;}
if(capacity<size){cri_report_error(0,D_08953CA4);return -1;}
if(offset.offset<0){cri_report_error(0,D_08953CD8);return -1;}
p->name=name;p->x20=x20;{s32 t55=b55;p->b58=b58;p->b55=t55;}p->x1c=x1c;p->b59=b59;p->value8=value8;p->offset=offset.offset;{s32 t50=x50;p->kind=kind;p->x50=t50;}p->b5a=0;p->mode=mode;p->size=size;p->capacity=capacity;p->b57=0;p->x44=0;p->x48=0;p->x10=0;p->x14=0;p->b54=0;p->x18=0;
{s32 state;if(size>0){if(capacity>0){state=1;goto ready;}} OffsetChoice choice=offset;choice.s.kind=kind;choice.s.mode=mode;if((__builtin_expect(choice.s.kind!=0,1)&&!(s8)choice.s.mode)||(!choice.s.kind&&(s8)mode))state=6;else state=1;ready:p->state=state;}return 0;}