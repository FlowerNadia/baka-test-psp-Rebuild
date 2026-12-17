extern void adx_enter_noop(void),adx_leave_noop(void),adxsjd_set_header_error_suppression(s32);
extern s32 adxsjd_get_header_error_suppression(void),adxt_Create(s32,s32,s32);
extern void adxsjd_set_end_padding_skip(void *,s32);
typedef struct { char pad[4]; void *p; char pad2[0x90]; u8 flag; } ObjA;
void adxt_set_allow_unaligned_header(s32 a){adx_enter_noop();adxsjd_set_header_error_suppression(a);adx_leave_noop();}
s32 adxt_get_allow_unaligned_header(void){s32 r;adx_enter_noop();r=adxsjd_get_header_error_suppression();adx_leave_noop();return r;}
void adxt_set_zero_skip_flag(ObjA *a,s32 b){a->flag=b;if(a->p)adxsjd_set_end_padding_skip(a->p,b);}
s32 adxt_create_player(s32 a,s32 b,s32 c){s32 r;adx_enter_noop();r=adxt_Create(a,b,c);adx_leave_noop();return r;}