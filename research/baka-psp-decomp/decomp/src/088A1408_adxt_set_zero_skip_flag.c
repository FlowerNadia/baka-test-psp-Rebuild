extern void adxsjd_set_end_padding_skip(void *,s32);
typedef struct { char pad[4]; void *p; char pad2[0x90]; u8 flag; } ObjA;
void adxt_set_zero_skip_flag(ObjA *a,s32 b,void *p){p=a->p;a->flag=b;if(__builtin_expect(p != 0,0))adxsjd_set_end_padding_skip(p,b);}