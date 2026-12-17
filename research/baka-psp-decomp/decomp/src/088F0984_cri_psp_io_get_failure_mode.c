extern s32 cri_psp_io_failure_mode;
s32 cri_psp_io_get_failure_mode(void){return cri_psp_io_failure_mode;}
extern s32 cri_io_get_size(s32,s32,void*);
s32 cri_loader_get_source_size(s32 *p,s32 *out){
s32 tmp[2],x,y,r,t=p[0xE4/4];
if(t>0) goto cached;
if(t!=0 || p[0xE0/4]==0){
 if(p[0xA4/4] && p[0x100/4]){
  if(cri_io_get_size(p[0xA4/4],p[0x100/4],tmp)==0){
   if(tmp[1]<0)r=-1;else{x=tmp[0];y=tmp[1];r=0;goto write;}
  }else r=-1;
 }else{x=-1;y=-1;r=-1;goto write;}
}else{
cached:x=p[0xE0/4];y=p[0xE4/4];r=0;
write:out[0]=x;out[1]=y;
}return r;
}
extern s32 cri_atomic_exchange_s32(s32,s32);
extern s32 cri_loader_resolve_source(s32,s32,s32,s32,s32);
extern void cri_report_error_code(s32,char*,s32,s32,s32);
extern char D_08953814[];
s32 cri_loader_prepare_source(s32 a,s32 b,s32 c,s32 d,s32 e){
s32 r,t=a+0xAC;
if(cri_atomic_exchange_s32(t,1)!=1){r=cri_loader_resolve_source(a,b,c,d,e);cri_atomic_exchange_s32(t,0);}
else{cri_report_error_code(0,D_08953814,-4,d,e);r=-4;}return r;}
extern s32 cri_loader_start_read(s32,s32,s32,s32,s32,s32);
extern void cri_report_error(s32,char*);
extern char D_08953820[];
s32 cri_loader_submit_range(s32 a,s32 b,s32 c,s32 d,s32 lo,s32 hi,s32 buf,s32 pad,s32 lo2,s32 hi2){
s32 x=0,y=0;
if(hi>0)x=1;else if(hi==0 && lo<0)x=1;
if(hi2>0)y=1;else if(hi2==0 && lo2<0)y=1;
if(x|y){cri_report_error(0,D_08953820);return -2;}
return cri_loader_start_read(a,buf,c,d,lo2,buf);
}