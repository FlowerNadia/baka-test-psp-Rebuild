extern s32 cri_psp_io_failure_mode;
s32 cri_psp_io_get_failure_mode(void){return cri_psp_io_failure_mode;}
extern s32 cri_io_get_size(s32,s32,void*);
s32 cri_loader_get_source_size(s32*p,s32*out){
s64 tmp;s32 x,y,r;
if(*(s64*)(p+56)>0)goto cached;
if(p[41] && p[64]){
if(!cri_io_get_size(p[41],p[64],&tmp)){
if(tmp<0)r=-1;else{x=(u32)tmp;y=tmp>>32;r=0;goto write;}
}else r=-1;
}else{x=-1;y=-1;r=-1;goto write;}
goto done;
cached:x=p[56];y=p[57];r=0;
write:out[0]=x;out[1]=y;
done:return r;
}
extern s32 cri_atomic_exchange_s32(s32,s32);
extern s32 cri_loader_resolve_source(s32,s32,s32,s32,s32);
extern void cri_report_error_code(s32,char*,s32);
extern char D_08953814[];
s32 cri_loader_prepare_source(s32 a,s32 b,s32 c,s32 d,s32 e){
s32 r,t=a+0xAC;
if(cri_atomic_exchange_s32(t,1)!=1){r=cri_loader_resolve_source(a,b,c,d,e);cri_atomic_exchange_s32(t,0);}
else{cri_report_error_code(0,D_08953814,-4);return -4;}return r;}
extern s32 cri_loader_start_read(s32,s32,s32,s32,s32,s32);
extern void cri_report_error(s32,char*);
extern char D_08953820[];
s32 cri_loader_submit_range(s32 a,s32 b,s32 c,s32 d,s64 size,void *buf,s64 size2){
if((size>0x7fffffffLL)|(size2>0x7fffffffLL)){cri_report_error(0,D_08953820);return -2;}
return cri_loader_start_read(a,(s32)buf,c,d,(s32)size,(s32)buf);
}