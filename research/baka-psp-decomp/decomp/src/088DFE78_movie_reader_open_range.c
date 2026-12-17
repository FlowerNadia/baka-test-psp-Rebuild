s32 adxstmf_close_async(s32);s32 adxstmf_open_range_async(s32,s32,s32,s32,s64);s32 adxstmf_set_boundary_sector(s32,s32);
static __inline s64 widen_mul(s32 a,s32 b){return(s64)a*b;}
void movie_reader_open_range(s32 a,s32 b,s32 c,s32 d,s32 e){adxstmf_close_async(a);adxstmf_open_range_async(a,b,c,d,widen_mul((s16)0x800,e));adxstmf_set_boundary_sector(a,e);}
extern char D_089515C4[],D_089515D0[],D_089515DC[];
s32 cri_report_error_code(void*,char*,s32);
s64 crifs_get_file_size64(s64*p){if(p)return p[1];cri_report_error_code(p,D_089515C4,-2);return 0;}
s32 crifs_get_file_size_high(s32*p){if(p)return p[3];cri_report_error_code(p,D_089515D0,-2);return 0;}
s32 crifs_get_file_size_low(s32*p){if(p)return p[2];cri_report_error_code(p,D_089515DC,-2);return 0;}