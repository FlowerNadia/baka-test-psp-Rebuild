typedef struct { s32 fd,unk4,type; char *path; s32 flags,mode; s64 size,done,result; s32 unk30,unk34; s32 error; volatile s32 reopen; } Io;
extern s64 cri_native_io_lseek(s32,s64,s32);
extern s32 cri_native_io_read(s32,void*,s32);
extern s32 cri_io_begin_power_check(void),cri_io_end_power_check(void),cri_ms_should_abort_io(s32,s32);
extern void cri_ms_set_io_busy(s32),cri_set_non_ms_error_flag(s32),cri_ms_close_tracked_files(void);
extern s32 cri_native_io_open(char*,s32,s32),cri_native_io_close(s32),cri_psp_io_map_failure(void);
typedef s32 (*IoCb)(s32,char*,s32,s32);
extern IoCb cri_get_edat_open_hook(void),cri_get_extension_open_hook(void);
extern s32 cri_path_has_edat_suffix(char*),cri_path_matches_hook_extension(char*);
extern void cri_report_error(s32,char*);
extern s32 cri_psp_last_io_error;
extern char D_08953254[],D_08953278[],D_089532A8[],D_089532CC[],D_089532F0[],D_08953314[],D_08953338[],D_0895335C[];
s32 cri_psp_io_read(Io *p,s32 unused,s64 off,s64 req,void *buf,s64 cap) {
s64 count,pos; s32 stamp,err,result,check,check2; IoCb cb; s32 ret;
p->result=-1; p->done=0;
if(p->error==1) { return -1; }
count=req<cap?req:cap;
if(p->size<off || p->size<off+req) { return -1; }
if(p->type==2) {
cri_ms_set_io_busy(1);
if(cri_ms_should_abort_io(0,0)==1) goto cancel;
if(p->reopen==1) {
stamp=cri_io_begin_power_check();
p->fd=cri_native_io_open(p->path,p->flags,p->mode);
err=cri_io_end_power_check();
if(p->fd>=0) p->reopen=0;
if(cri_ms_should_abort_io(stamp,err)==1) goto cancel;
if(p->fd<0) {
cri_psp_last_io_error=p->fd; cri_ms_set_io_busy(0); p->error=1;
if(p->fd==(s32)0x80010002) { cri_report_error(1,D_0895335C); return -11; }
cri_report_error(1,D_08953338); return -1;
}
cb=cri_get_edat_open_hook();
if(cb && (check=cri_path_has_edat_suffix(p->path))==1 && ((s32 (*)(s32,char*))cb)(p->fd,p->path)) {
if(cri_native_io_close(p->fd)==0) { close1: p->reopen=check; p->error=check; cri_ms_set_io_busy(0); return -1; }
cri_report_error(1,D_08953314); goto close1;
}
cb=cri_get_extension_open_hook();
if(cb && (check2=cri_path_matches_hook_extension(p->path))==1 && cb(p->fd,p->path,0,0)) {
if(cri_native_io_close(p->fd)==0) { p->error=check2; reopen2: p->reopen=check2; cri_ms_set_io_busy(0); return -1; }
cri_report_error(1,D_089532F0); p->error=check2; goto reopen2;
}
stamp=cri_io_begin_power_check();
pos=cri_native_io_lseek(p->fd,0,2);
err=cri_io_end_power_check();
if(cri_ms_should_abort_io(stamp,err)==1) goto cancel;
if(pos<0 || p->size!=pos) {
{ s32 level=1; char *message=D_089532CC; cri_psp_last_io_error=(s32)pos; cri_report_error(level,message); } p->error=1; cri_ms_set_io_busy(0); return -1;
}
}
}
stamp=cri_io_begin_power_check();
pos=cri_native_io_lseek(p->fd,off,0);
err=cri_io_end_power_check();
if(p->type==2) {
if(cri_ms_should_abort_io(stamp,err)==1) goto cancel;
if(pos<0) {
cri_psp_last_io_error=(s32)pos; cri_report_error(1,D_089532A8); p->error=1; cri_ms_set_io_busy(0); return -1;
}
} else if(pos<0) { goto nativeError; }
stamp=cri_io_begin_power_check();
result=cri_native_io_read(p->fd,buf,(s32)count);
err=cri_io_end_power_check();
if(p->type==2) {
if(cri_ms_should_abort_io(stamp,err)==1) goto cancel;
if(result<0) {
cri_psp_last_io_error=result; p->error=1; cri_ms_set_io_busy(0);
if(result==(s32)0x80510207) { cri_report_error(1,D_08953278); return -12; }
cri_report_error(1,D_08953254); return -1;
}
cri_ms_set_io_busy(0);
} else if(result<0) { goto nativeError; }
else cri_set_non_ms_error_flag(0);
ret=0; p->done=count; p->result=result; goto out;
nativeError: return cri_psp_io_map_failure();
cancel: cri_ms_close_tracked_files(); cri_ms_set_io_busy(0); return -2;
cancelled: cri_ms_set_io_busy(0); return -1;
out: return ret;

}
