extern char D_08954D3C[],D_08954D4C[],D_08954D50[],D_08954D58[],D_08954D5C[],D_08954D60[],D_08954D64[],D_08954D70[];
extern f64 soft_extend_f32_to_f64(f32);
extern s32 libc_printf(char*,...);
typedef union {u8 u8v;s8 s8v;u16 u16v;s16 s16v;s32 i; s64 l;u64 ul;f32 f;f64 d;char*s;u32 w[4];} Val;
typedef struct {s32 a,b;Val v;} Box;
void cri_utf_print_value(u32 type,Box*p){
switch(type){
case 0:libc_printf(D_08954D4C,p->v.u8v);break;
case 1:libc_printf(D_08954D4C,p->v.s8v);break;
case 2:libc_printf(D_08954D4C,p->v.u16v);break;
case 3:libc_printf(D_08954D4C,p->v.s16v);break;
case 4:case 5:libc_printf(D_08954D4C,p->v.i);break;
case 6:case 7:libc_printf(D_08954D50,p->v.l);break;
case 8:libc_printf(D_08954D58,soft_extend_f32_to_f64(p->v.f));break;
case 9:libc_printf(D_08954D5C,p->v.d);break;
case 10:libc_printf(D_08954D60,p->v.s);break;
case 11:libc_printf(D_08954D64,p->v.w[0],p->v.w[1]);break;
case 12:{u32 last=p->v.w[2];libc_printf(D_08954D70,(u32)((p->v.ul&0xffffffff00000000ULL)>>32),(u32)((p->v.ul&0xffff0000ULL)>>16),(u16)p->v.ul,(u32)((*(s64*)&p->v.w[2]&0xffff000000000000LL)>>48),(u32)((*(s64*)&p->v.w[2]&0xffff00000000LL)>>32),last);break;}
default:libc_printf(D_08954D60,D_08954D3C);break;
}}