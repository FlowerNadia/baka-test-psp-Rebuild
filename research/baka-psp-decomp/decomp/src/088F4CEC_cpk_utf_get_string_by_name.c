extern s32 cri_utf_find_column(s32,s32);
extern s32 cri_utf_get_string(s32,s32,s32);
s32 cpk_utf_get_string_by_name(s32 a,s32 b,s32 c){s32 t=cri_utf_find_column(a,c),r=0;if(t>=0)r=cri_utf_get_string(a,b,t);return r;}
extern s32 libc_memcmp(const void*,const void*,s32);
extern char D_08954720[],D_0895472C[],D_08954774[];
extern void cri_report_error(s32,const char*);
s32 cpk_has_utf_signature(void*p,s32 n){s32 r=0;if(n>=8)r=libc_memcmp(p,D_08954720,8)==0;return r;}
void cri_allocator_set_alloc(s32*p,s32 a,s32 b){if(p[4]==0){p[1]=b;p[0]=a;}else cri_report_error(0,D_0895472C);}
void cri_allocator_set_free(s32*p,s32 a,s32 b){if(p[4]==0){p[3]=b;p[2]=a;}else cri_report_error(0,D_08954774);}