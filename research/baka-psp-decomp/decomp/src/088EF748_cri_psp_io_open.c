typedef struct FileHandle { s32 fd; s32 device; s32 kind; const char *path; s32 flags; s32 mode; volatile s64 size; u8 pad20[24]; s32 a38; s32 closed; } FileHandle;
extern FileHandle *cri_io_alloc_handle(s32);
extern u32 cri_psp_io_handle_size(void);
extern void *memset(void*,s32,u32);
extern s32 cri_psp_io_get_device_id(const char *,s32*); extern s32 cri_psp_io_classify_path(const char *,s32*);
extern s32 cri_path_has_edat_suffix(const char *);extern s32 cri_path_matches_hook_extension(const char *);
extern s32 (*cri_get_edat_open_hook(void))(s32,const char*);
extern s32 (*cri_get_extension_open_hook(void))(s32,const char*,s32,s32);
extern s32 cri_native_io_open(const char*,s32,s32);extern s64 cri_native_io_lseek(s32,s64,s32);
extern s32 cri_native_io_close(s32);extern s32 cri_io_begin_power_check(void);extern s32 cri_io_end_power_check(void);extern s32 cri_umd_get_drive_status(void);extern s32 cri_umd_get_drive_status_clear_aux(s32*);extern s32 cri_umd_both_status_bit5_no_aux(s32,s32,s32);
extern void cri_set_non_ms_error_flag(s32);extern void cri_ms_register_file(FileHandle*);extern void cri_ms_unregister_file(FileHandle*);extern void cri_ms_set_io_busy(s32);extern s32 cri_ms_should_abort_io(s32,s32);extern void cri_io_free_handle(FileHandle*);extern s32 cri_psp_io_map_failure(void);extern void cri_ms_close_tracked_files(void);extern void cri_report_error(s32,const char*,...);
extern s32 cri_psp_extra_open_flags,cri_psp_last_io_error;
extern char D_08952FF0[],D_08953014[],D_08953038[],D_0895305C[],D_08953080[],D_089530A4[],D_089530E0[],D_08953120[],D_08953160[],D_08953184[],D_089531C0[];
s32 cri_psp_io_open(const char *path,u32 mode,s32 access,FileHandle *volatile *out){
 FileHandle *p; s32 flags,begin,oldError,end,ctx,local,r1,r2,ret; s64 size;
 s32 (*hook)(s32,const char*);s32 (*hook4)(s32,const char*,s32,s32);
 *out=0;p=cri_io_alloc_handle(0);
 if((p==0)|(cri_psp_io_handle_size()<0x40))goto alloc_error;
 memset(p,0,0x40);p->a38=0;p->closed=0;
 cri_psp_io_get_device_id(path,&p->device);cri_psp_io_classify_path(path,&p->kind);
 flags=0x602;switch((u32)access){case 1:break;case 0:flags=1;break;case 2:flags=3;break;default:flags=1;break;}
 switch(mode){case 0:flags|=0x100;break;case 1:case 4:flags|=0x200;break;case 2:flags|=0xA00;break;case 3:break;case 5:flags|=0x400;break;}
 flags|=cri_psp_extra_open_flags;hook=cri_get_edat_open_hook();if(hook&&cri_path_has_edat_suffix(path)==1)flags|=0x40000000;
 hook4=cri_get_extension_open_hook();if(hook4&&cri_path_matches_hook_extension(path)==1)flags|=0x40000000;
 p->path=path;p->flags=flags;p->mode=0x21A4;
 if(p->kind==2){cri_ms_set_io_busy(1);if(cri_ms_should_abort_io(0,0)==1){cri_ms_close_tracked_files();goto disable_timeout;}}
 begin=cri_io_begin_power_check();oldError=cri_umd_get_drive_status();
 p->fd=cri_native_io_open(path,flags,0x21A4);end=cri_io_end_power_check();ctx=cri_umd_get_drive_status_clear_aux(&local);
 if(p->kind==2){
  if(p->fd>=0){cri_ms_register_file(p);p->closed=0;}
  if(cri_ms_should_abort_io(begin,end)==1)goto timeout;
  if(p->fd<0){cri_psp_last_io_error=p->fd;cri_ms_set_io_busy(0);
   if(p->fd==(s32)0x80010002){cri_report_error(1,D_08953184);cri_io_free_handle(p);return -11;}
   cri_report_error(1,D_08953160);goto free_fail;
  }
 }else if(p->fd<0)goto open_error;
 if(hook&&((r1=cri_path_has_edat_suffix(path))==1)&&hook(p->fd,path)){
  if(cri_native_io_close(p->fd))cri_report_error(1,D_08953080);
  {s32 kind=p->kind;p->closed=r1;if(kind==2)goto async_fail;goto free_fail;}
 }
 if(hook4&&((r2=cri_path_matches_hook_extension(path))==1)&&hook4(p->fd,path,0,0)){
  if(cri_native_io_close(p->fd))cri_report_error(1,D_0895305C);
  {s32 kind=p->kind;p->closed=r2;if(kind==2)goto async_fail;goto free_fail;}
 }
 begin=cri_io_begin_power_check();size=cri_native_io_lseek(p->fd,0,2);end=cri_io_end_power_check();
 if(p->kind==2){
  if(cri_ms_should_abort_io(begin,end)==1)goto timeout;
  if(size<0){cri_psp_last_io_error=(s32)size;cri_report_error(1,D_08953014);
   if(cri_native_io_close(p->fd))cri_report_error(1,D_08953038);
   p->closed=1;goto async_fail;
  }cri_ms_set_io_busy(0);
 }else{
  if(size<0){if(cri_native_io_close(p->fd))cri_report_error(1,D_08952FF0);p->closed=1;goto sync_fail;}
  cri_set_non_ms_error_flag(0);
 }
 p->size=size;ret=0;goto done;
sync_fail:
 cri_io_free_handle(p);return cri_psp_io_map_failure();
async_fail:
 cri_ms_unregister_file(p);cri_ms_set_io_busy(0);
free_fail:
 cri_io_free_handle(p);return -1;
timeout:
 cri_ms_close_tracked_files();cri_ms_unregister_file(p);
disable_timeout:
 cri_ms_set_io_busy(0);cri_io_free_handle(p);return -2;
alloc_error:
 cri_report_error(0,D_089531C0);if(p)cri_io_free_handle(p);return -1;
open_error:
 if(hook&&cri_path_has_edat_suffix(path)==1)goto edata;
 if(p->kind==0){if(p->fd==(s32)0x80010002&&cri_umd_both_status_bit5_no_aux(oldError,ctx,local)==1){cri_report_error(0,D_089530E0);goto free_fail;}}
 else if(p->fd==(s32)0x80010002){cri_report_error(0,D_08953120);goto free_fail;}
 goto sync_fail;
edata:
 cri_report_error(0,D_089530A4);goto free_fail;
done:
 *out=p;return ret;
}
