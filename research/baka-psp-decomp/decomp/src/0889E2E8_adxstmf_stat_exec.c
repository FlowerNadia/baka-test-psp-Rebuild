typedef struct ADXState { s8 pad0,state,paused,pad3; s32 pad4,handle,start; s64 size; s32 count; u8 pad1c[0x2c]; u8 flags; s8 pending,reset,flag,request,opened; u8 pad4e[6]; s32 name,mode,error; } ADXState;
extern void adxstmf_lock(void),adxstmf_unlock(void),adxstmf_enter_noop(void),adxstmf_leave_noop(void);
extern void adxstmf_seek_and_read(ADXState*),cvfs_close(s32),cvfs_seek(s32,s32,s32),adx_report_error_pair(void*,s32);
extern s32 cvfs_open(s32,s32,s32),cvfs_get_file_size(s32),cvfs_tell(s32),cvfs_get_status(s32),cvfs_get_file_size_by_handle(s32);
extern char D_08949ECC[],D_08949EF8[];
void adxstmf_stat_exec(ADXState *p) {
 s32 fresh=0,n,v,h; s64 size;
 if(p->paused==0) {
  if(p->request==1){ p->request=0; if(p->flag==0)p->state=1; }
  if(p->reset==1){h=p->handle;if(h){p->handle=0;cvfs_close(h);}adxstmf_lock();p->reset=0;p->opened=0;adxstmf_unlock();}
  adxstmf_lock();fresh=0;
  if(p->pending==1){
   if((*(u32*)&p->flags&0xffff00)==0x10100)return;
   if(p->opened==0){
    p->opened=1;fresh=1;adxstmf_unlock();
    if(!p->handle){p->handle=cvfs_open(p->name,p->mode,0);if(!p->handle){adx_report_error_pair(D_08949EF8,p->name);goto fail;}}
   }
   if(p->opened==1){
    if(!fresh)adxstmf_unlock();
    if((*(u32*)&p->flags&0xffff00)==0x10100)return;
    if(!p->mode){size=cvfs_get_file_size_by_handle(p->handle);if(size<0)size=cvfs_get_file_size(p->name);n=(size+2047)/2048;}
    else {cvfs_seek(p->handle,0,2);n=cvfs_tell(p->handle);size=(s32)(n<<11);cvfs_seek(p->handle,0,0);}
    if(p->size==0x7ffff800LL){p->size=size;p->count=n;}
    v=p->start;if(n<v){p->start=n;v=n;}
    if(n<p->count+v){p->count=n-v;p->size=(s64)(n-v)*2048;}
    adxstmf_enter_noop();p->error=0;if(p->count<0)p->error=p->count;
    adxstmf_leave_noop();p->pending=0;
    if(cvfs_get_status(p->handle)==3){
     adx_report_error_pair(D_08949ECC,p->name);h=p->handle;if(h){p->handle=0;cvfs_close(h);}
fail:p->state=4;p->opened=0;p->pending=0;return;
    }
   }
  }else adxstmf_unlock();
  if(p->flag==1)p->flag=0;
 }
 if(p->state==2 && p->opened==1 && p->pending==0)adxstmf_seek_and_read(p);
}