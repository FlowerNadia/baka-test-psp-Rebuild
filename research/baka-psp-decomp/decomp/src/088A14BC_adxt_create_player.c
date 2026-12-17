extern void adx_enter_noop(void),adx_leave_noop(void),adxsjd_set_end_padding_skip(void *);
extern s32 adxt_Create(s32,s32,s32);
typedef struct {char x[4];void *p;char y[0x90];u8 flag;} ObjA;
void adxt_set_zero_skip_flag(ObjA *a,s32 b){a->flag=b;if(a->p)adxsjd_set_end_padding_skip(a->p);}
s32 adxt_create_player(s32 a,s32 b,s32 c){s32 r;adx_enter_noop();r=adxt_Create(a,b,c);adx_leave_noop();return r;}