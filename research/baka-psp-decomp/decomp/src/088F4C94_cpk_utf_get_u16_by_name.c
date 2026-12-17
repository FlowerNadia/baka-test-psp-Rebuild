extern s32 cri_utf_find_column(s32,s32); extern s32 cri_utf_get_string(s32,s32,s32); extern s32 cri_utf_get_u16(s32,s32,s32);
typedef struct {s32 x[8];} Info; extern void cri_utf_get_value(s32,s32,s32,Info *);
s32 cpk_utf_get_blob_by_name(s32 a,s32 b,s32 c,s32 *d) { volatile Info i; s32 t=cri_utf_find_column(a,c),r=0; if(t>=0) { cri_utf_get_value(a,b,t,(Info *)&i); r=i.x[2]; *d=i.x[3]; } else *d=-1; return r; }
s32 cpk_utf_get_string_by_name(s32 a,s32 b,s32 c) {s32 t=cri_utf_find_column(a,c),r=0;if(t>=0)r=cri_utf_get_string(a,b,t);return r;}
s32 cpk_utf_get_u16_by_name(s32 a,s32 b,s32 c) {s32 t=cri_utf_find_column(a,c),r=0;if(t>=0)r=cri_utf_get_u16(a,b,t);return r;}
s32 cpk_check_magic(s8 *p){s32 r=0;if(p[0]=='C' && p[1]=='P' && p[2]=='K' && p[3]==' ') r=1;return r;}