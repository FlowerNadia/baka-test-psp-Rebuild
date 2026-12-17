typedef struct {u32 a,b;u32*commands;}Gu;
extern Gu*D_08AE9C88;extern void gu_set_context_matrix(Gu*,s32,s32);
void gu_set_matrix(s32 a,s32 b){gu_set_context_matrix(D_08AE9C88,a,b);}
s32 libc_longjmp(void*a,s32 b){if(b==0)b=1;return b;}
s32 libc_setjmp(void*a){return __builtin_setjmp(a);}
extern void soft_pack_f32(s32*);
void soft_make_f32(s32 a,s32 b,s32 c,s32 d){s32 args[4];args[0]=a;args[1]=b;args[2]=c;args[3]=d;soft_pack_f32(args);}