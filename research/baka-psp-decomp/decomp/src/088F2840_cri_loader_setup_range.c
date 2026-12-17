typedef struct Load4 {
char pad[0x90]; s32 handle,device,compdevice,loading,id,deviceId,name;
char padAC[8]; s8 b4,b5,b6,b7,b8,b9; char padBA[18];
s32 cc; char padD0[4];s32 d4,d8;char padDC[4];
union {s64 length; struct {u32 lenlo;s32 lenhi;};}; s32 flags,padEC; s64 base,stored; s32 result,pad104;volatile s64 offset;s32 buffer;
} Load4;
extern s32 cri_get_decoder(s32);
extern void cri_loader_set_state_atomic(Load4*,s32);
extern s32 cri_read_job_get_state(s32);
extern s32 cri_read_job_get_io_handle(s32);
extern s32 cri_read_job_configure(s32,s32,s32,s8,s8,s32,s32,s32,s32,s8,s64,s32,s32,s32);
extern void cri_loader_process_job(void);
extern void cri_device_task_init(void*,s32,void*,Load4*);
extern void cri_report_error(s32,char*);
extern void cri_report_error_code(s32,char*,s32);
extern void (* volatile cri_loader_event_callback)(s32,s32,s32,s32,s32,s64,s64,s32,s64,s32,s32);
extern s32 cri_loader_event_user;
extern char D_089539E4[],D_08953A24[],D_08953A78[],D_08953AB4[],D_08953AD8[],D_08953AE4[];
s32 cri_loader_setup_range(Load4 *f,s64 offset,s32 size,s32 buf,s32 cap) {
 s32 extra,decomp,event,r; s8 mode,flag;
 if(f->loading==1){cri_report_error(0,D_08953AE4);return -1;}
 decomp=0;
 if((cap|size)<0){cri_report_error_code(0,D_08953AD8,-2);return -2;}
 extra=0;
 if(f->buffer==0 || offset!=0 || size==0 || (s64)size<f->length || (s64)cap<f->length) flag=0;
 else flag=f->b8;
 if(f->length!=f->stored) {
  if(offset!=0){cri_report_error(0,D_089539E4);cri_loader_set_state_atomic(f,3);return -1;}
  if(size>0 && (s64)size<f->length){cri_report_error(0,D_08953A24);cri_loader_set_state_atomic(f,3);return -1;}
  if(cap>0 && (s64)cap<f->length){cri_report_error(0,D_08953A78);cri_loader_set_state_atomic(f,3);return -1;}
  if((size!=0)&(cap!=0)){extra=cri_get_decoder(0);decomp=1;}
 }
 if(!f->device || (decomp && !f->compdevice)){cri_report_error(0,D_08953AB4);cri_loader_set_state_atomic(f,3);return -1;}
 if(!f->b5 && f->stored>=0 && offset+size>f->stored) size=(u32)f->stored-(u32)offset;
 cri_loader_set_state_atomic(f,0); f->b9=0;
 mode=0; if(!f->b4)mode=f->b7;
 f->offset=offset;
 if(cri_loader_event_callback) {
  event=2; if(size<=0){event=1; if(f->b7)event=3;}
  cri_loader_event_callback(cri_loader_event_user,f->name,event,f->d8,f->d4,offset,(s64)size,f->flags,f->base+f->offset,f->cc,f->id);
 }
 r=cri_read_job_configure(f->handle,f->deviceId,f->result,mode,flag,f->buffer,decomp,extra,f->flags,f->b6,f->base+f->offset,size,buf,cap);
 if(r){cri_loader_set_state_atomic(f,3);return r;}
 if(cri_read_job_get_state(f->handle)==6){f->result=cri_read_job_get_io_handle(f->handle);cri_loader_set_state_atomic(f,2);return 0;}
 cri_device_task_init((char*)f+12,f->name,cri_loader_process_job,f);cri_loader_set_state_atomic(f,1);
 return 0;
}
