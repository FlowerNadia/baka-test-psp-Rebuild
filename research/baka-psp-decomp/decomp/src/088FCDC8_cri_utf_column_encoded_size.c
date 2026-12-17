extern s32 D_08962F40[]; extern char D_08954D3C[],*D_08962F0C[];
extern s32 cri_utf_table_header_size(void);
__attribute__((noinline)) s32 cri_utf_type_size(u32 a){s32 r=0;if(a<13)r=D_08962F40[a];return r;}
s32 cri_utf_peek_column_count(u8 *a,u32 n){s32 off=cri_utf_table_header_size();u8 *p; s32 r=0; a+=off;p=a;if(n>=(u32)(off+2))r=(p[0]<<8)|p[1];return r;}
char *cri_utf_type_label(u32 a){char *r=D_08954D3C;if(a<13)r=D_08962F0C[a];return r;}
s32 cri_utf_column_encoded_size(s32 a){u32 b=(u8)a;u32 bit=__builtin_allegrex_ext(b,4,1);s32 r=1;if(bit)r=5;if(__builtin_allegrex_ext(b,5,1))r+=cri_utf_type_size(b&15);return r;}