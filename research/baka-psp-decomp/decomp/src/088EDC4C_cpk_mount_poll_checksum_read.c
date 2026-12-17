typedef struct {u8 pad[0x194];s32 state;void*handle;} Toc;
extern void cri_loader_get_status(void*,s32*);
extern s32 cpk_mount_get_loader_error(Toc*),cpk_mount_get_table_buffer(Toc*,s32),cpk_verify_table_packet(void*,s32,s32);
extern void cpk_mount_free_table_buffer(Toc*,s32),cri_report_error_arg(s32,char*,s32);
extern char D_08952C00[],D_08952C30[];
s32 cpk_mount_poll_checksum_read(Toc*p,s32 n) {
 s32 status, v,st;
 cri_loader_get_status(p->handle,&status);
 st=status; if(st!=3){if(st==2)goto handle;}
 else {
 if(cpk_mount_get_loader_error(p)==-12)p->state=2;else p->state=1;cri_report_error_arg(1,D_08952C30,n); st=status;
 handle:
  if(st!=2){}else if(cpk_verify_table_packet((char*)p+0x28,n,cpk_mount_get_table_buffer(p,0))!=0){p->state=st;cri_report_error_arg(1,D_08952C00,n);}
 cpk_mount_free_table_buffer(p,0); return status;
 }return st;
}