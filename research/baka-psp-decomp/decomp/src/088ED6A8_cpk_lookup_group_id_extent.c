extern s32 cri_ms_io_busy;void cri_ms_set_io_busy(s32 a){cri_ms_io_busy=a;}
extern char D_08953BC8[],D_08953BE0[];
s32 cri_report_error_code(s32,const char*,s32);
s32 cri_loader_set_skip_stored_size_clamp(void*p,s32 n){if(p){*((s8*)p+0xB5)=n;return 0;}cri_report_error_code(0,D_08953BC8,-2);return -2;}
s32 cri_loader_get_priority(void*p,s32*out){if(!p){cri_report_error_code(0,D_08953BE0,-2);return -2;}if(out)*out=*(s32*)((u8*)p+0xA8);return 0;}
typedef struct {s32 a,b,c;void*d;s32 e;u16 f,g;u8 pad[8];u8 buf[32];} Packet;
s32 cpk_has_ready_itoc(void);s32 cpk_lookup_group_extent(s32,Packet*,s32);
s32 cpk_lookup_group_id_extent(s32 a,s32 b,s32 c,s32 d,s32 e){u16 low=d;Packet p;s32 t=cpk_has_ready_itoc();s32 r=0;if(t==1){p.a=b;p.b=c;p.c=0;p.d=p.buf;p.f=low;p.e=t;p.g=0x4944;r=cpk_lookup_group_extent(a,&p,e);}return r;}