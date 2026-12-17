extern s32 D_08AE7BB4;
void cri_utf_set_alloc_error_reporting(s32 a){D_08AE7BB4=a;}
void cri_utf_alloc(void *a){(*(s32 (**)(s32))a)(*(s32*)((u8*)a+8));}
void cri_utf_free(void *a){(*(s32 (**)(s32))((u8*)a+4))(*(s32*)((u8*)a+8));}
s32 cri_utf_work_size(s32 a){return a*40+96;}