extern s32 cri_power_event_flags;
extern char D_089537E4[],D_089537F0[],D_089537FC[],D_08953808[];
extern void cri_report_error_code(s32,char*,s32);
extern s32 cri_loader_submit_range(s32,char*,s32,s32,s32,s32,s32,s32,s32,s32);
extern s32 cri_loader_start_read(s32,char*,s64,s32,s32,s32);
extern s32 cri_atomic_exchange_s32(s32,s32);
extern s32 cri_loader_get_source_size(s32,s32);
s32 cri_power_get_event_flags(void){return cri_power_event_flags;}
s32 cri_loader_read_range(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g,s32 h,s32 i,s32 j){
if(a)return cri_loader_submit_range(a,D_089537E4,c,d,e,f,g,h,i,j);
cri_report_error_code(0,D_089537E4,-2); return -2;
}
s32 cri_loader_read_range_i32(s32 a,s32 b,s32 c,s32 d,s32 e){
if(a)return cri_loader_start_read(a,D_089537F0,(s64)b,c,d,e);
cri_report_error_code(0,D_089537F0,-2);return -2;
}
s32 cri_loader_query_source_size(s32 a,s32 b){
s32 lock=a+0xAC,r;
if((a==0)|(b==0)){cri_report_error_code(0,D_089537FC,-2);return -2;}
if(cri_atomic_exchange_s32(lock,1)==1){cri_report_error_code(0,D_08953808,-4);return -4;}
r=cri_loader_get_source_size(a,b);cri_atomic_exchange_s32(lock,0);return r;
}