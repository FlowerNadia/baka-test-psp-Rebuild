typedef struct {s32 type;u8 p4[5];u8 indexed;u16 offset;u8 pC[12];union{u32 word;u16 half;} size;u8 p1C[12];} Field7;
typedef struct {u8 pad[36];u8 *data;u8 p28[6];u16 stride;u8 p30[4];Field7 *field;} Obj7;
u64 cri_utf_sum_aligned_sizes_u64(Obj7 *a,s32 row,u32 count,s32 idx,s32 align){
Field7 *f=&a->field[idx];s32 extra,mask;u64 total=0;extra=align-1;mask=~extra;u8 *p;
switch(f->type){case 4:
if(!f->indexed){align=(f->size.word+extra)&mask;return (u32)(align*count);} {u16 stride=a->stride;p=a->data+stride*row+f->offset;do{align=(((((u32)p[0]<<24)|(p[1]<<16)|(p[2]<<8)|p[3])+extra)&mask);total+=(u32)align;p+=stride;}while(count-- > 0);break;}
align=(f->size.word+extra)&mask;return (u32)(align*count);
case 2:
if(!f->indexed){align=(u16)((f->size.half+extra)&mask);return (u32)(align*count);} {u16 stride=a->stride;p=a->data+stride*row+f->offset;do{align=((((p[0]<<8)|p[1])+extra)&mask);total+=(u32)align;p+=stride;}while(count-- > 0);break;}
align=(u16)((f->size.half+extra)&mask);return (u32)(align*count);
default:break;}
return total;
}