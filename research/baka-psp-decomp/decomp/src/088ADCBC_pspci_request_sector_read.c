typedef struct File3 {s8 used,pad1,state,status;s32 pad4;s64 length;s32 sectors,pos,last;void*buffer;s32 request,pending,mode,pad2c;s64 result;s32 fd;char tail[68];} File3;
extern s64 pspci_seek_and_wait(File3*,s64,s32);
extern s32 sceIoRead(s32,void*,s32),sceIoReadAsync(s32,void*,s32),sceUmdGetDriveStat(void);
extern void *memset(void*,s32,s32);
extern s32 (*pspci_error_callback)(s32,char*,File3*);
extern s32 pspci_error_context,pspci_read_outstanding,pspci_async_enabled;
extern char D_0894BD1C[],D_0894BD40[],D_0894BD60[];
extern s8 pspci_file_pool[];
static inline s32 readSync3(s32 mode,s32 fd,void*buf,s32 n){s32 r;if(mode==2&&!(sceUmdGetDriveStat()&32))return -1;r=sceIoRead(fd,buf,n);if(mode==2&&!(sceUmdGetDriveStat()&32))return -2;return r;}
static inline s32 readAsync3(s32 mode,s32 fd,void*buf,s32 n){if(mode==2&&!(sceUmdGetDriveStat()&32))return -999;return sceIoReadAsync(fd,buf,n);}
typedef struct {s8 state,pad,mode;char rest[125];} ScanEntry;
static inline s32 any_busy8(void){s32 i;ScanEntry*p=(ScanEntry*)pspci_file_pool;for(i=0;i<40;i++,p++){if(p->state==1&&p->mode==2)return 1;}return 0;}
s32 pspci_request_sector_read(File3*f,s32 n,void*buf){
s32 busy,count,ret,bytes;s64 request,end;
if(!f){if(pspci_error_callback)pspci_error_callback(pspci_error_context,D_0894BD60,0);return 0;}
if(n<0){if(pspci_error_callback)pspci_error_callback(pspci_error_context,D_0894BD40,f);return 0;}
if(!buf){if(pspci_error_callback)pspci_error_callback(pspci_error_context,D_0894BD1C,f);return 0;}
busy=any_busy8();
if(busy==1)return 0;if(f->state==2)return 0;if(!n){f->state=1;return 0;}
{s32 remain=f->sectors-f->pos;count=remain>n?n:remain;}
request=(s64)(n<<11);f->buffer=buf;f->request=count;
if(request>f->length)request=f->length;
end=((s64)f->pos+f->request)<<11;
if(end>f->length){s32 extra=(u32)end-(u32)f->length;memset((char*)f->buffer+(f->request<<11)-extra,0,extra);}
if(f->pos!=f->last+f->request){if(pspci_seek_and_wait(f,(s64)(f->pos<<11),0)<0)return 0;}
bytes=(s32)request;
if(!pspci_async_enabled)ret=readSync3(f->mode,f->fd,f->buffer,bytes);else ret=readAsync3(f->mode,f->fd,f->buffer,bytes);
if(ret<0)return 0;
pspci_read_outstanding=1;f->result=0;f->status=2;f->state=2;f->pending=0;f->last=f->request;return f->request;
}
