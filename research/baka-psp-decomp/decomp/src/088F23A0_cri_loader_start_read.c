extern s32 cri_atomic_exchange_s32(s32,s32);extern s32 cri_loader_setup_range(s32,s64,s32,s32,s32);extern void cri_report_error_code(s32,char*,s32);extern void cri_loader_invoke_completion_callback(s32,s32);extern void cri_read_device_enqueue(s32,s32);extern char D_08953854[];
s32 cri_loader_start_read(s32 a,s64 offset,s32 e,s32 f,s32 g){
s32 lock=a+0xAC,r,kind;
if(cri_atomic_exchange_s32(lock,1)!=1){
*(s32*)(a+0xC4)=*(s32*)(a+0xBC);*(s32*)(a+0xC8)=*(s32*)(a+0xC0);
r=cri_loader_setup_range(a,offset,e,f,g);kind=*(s32*)(a+0x9C);
cri_atomic_exchange_s32(lock,0);
if(kind!=1)cri_loader_invoke_completion_callback(a,a+12);else cri_read_device_enqueue(*(s32*)(a+0x94),a+12);
}else{cri_report_error_code(0,D_08953854,-4);return -4;}return r;}