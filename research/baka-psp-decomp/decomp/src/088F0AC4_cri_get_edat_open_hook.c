extern s32 cri_edat_open_hook;
s32 cri_get_edat_open_hook(void){return cri_edat_open_hook;}
extern void cri_binder_mark_aux_fallback(s32,s32);
s32 cri_loader_classify_fallback_error(u32,s32) __attribute__((noinline));
void cri_loader_apply_fallback_source(s32 *p,s32 a,s32 b){s32 x,y;if(((p[0x114/4]==0)|(b==-2))==0){cri_binder_mark_aux_fallback(p[0xD0/4],cri_loader_classify_fallback_error(a,b));x=p[0x120/4];y=p[0x124/4];p[0x120/4]=-1;p[0x124/4]=-1;p[0xE8/4]=p[0x114/4];p[0x100/4]=p[0x118/4];p[0xF0/4]=x;p[0xF4/4]=y;p[0x114/4]=0;p[0x118/4]=0;}}
s32 cri_loader_classify_fallback_error(u32 a,s32 b){s32 r;if(a){if(a>=5U){if(a>=7U)r=0;else r=1;}else{r=3;if(b!=-11)r=b!=-12?2:1;}}else r=0;return r;}
extern s32 cri_loader_cancel_internal(s32,char*,s32);
extern s32 cri_atomic_exchange_s32();
extern void cri_report_error_code(s32,char*,s32);
extern char D_08953B74[],D_08953B80[];
s32 cri_loader_cancel(s32 a){s32 t=a+0xAC,r,v;if(a){if(cri_atomic_exchange_s32(t,1,-2)!=1){v=cri_loader_cancel_internal(a,D_08953B80,-4);cri_atomic_exchange_s32(t,0);r=v;}else{cri_report_error_code(0,D_08953B80,-4);r=-4;}}else{cri_report_error_code(0,D_08953B74,-2);r=-2;}return r;}