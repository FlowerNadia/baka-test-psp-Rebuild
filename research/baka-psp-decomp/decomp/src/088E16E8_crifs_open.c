/* Hypothesis: explicit late fail2 label creates target tiny bnel relocation island. */
typedef struct FileHandle { s8 active,flag1,flag2,pad3; s32 loader; s64 position; s32 c,pos,word18,word1c,word20,word24; } FileHandle;
extern FileHandle crifs_stream_pool[40];
extern char D_089515E8[],D_089515F4[],D_08951630[],D_08951664[],D_0895168C[],D_089516B4[];
extern void *memset(void*,s32,u32);
extern void crifs_build_full_path(char*,s32,const char*);
extern s32 crifs_resolve_binder(char*,s32*);
extern s32 cri_loader_create(s32*);
extern s32 cri_loader_prepare_path(s32,s32,s32);
extern s32 cri_loader_set_priority(s32,s32);
extern void cri_loader_set_auto_close(s32,s32);
extern s32 cri_loader_read_range(s32,s64,s64,s32,s64);
extern void cri_loader_get_status(s32,s32*);
extern void cri_zero_memory(void*,s32);
extern void cri_report_error(s32,const char*,...);
extern void cri_report_error_code(s32,const char*,s32);
extern s32 crifs_poll_open_size(FileHandle*);
extern void cri_fs_service(void),cri_thread_delay_ms(s32),crifs_close(FileHandle*);
FileHandle *crifs_open(const char *name,s32 unused,s32 mode) {
char path[256];s32 amount=0,status;
FileHandle *p,*q; s32 i,offset; const char *error;
memset(path,0,256);
if(!name){cri_report_error_code(0,D_089515E8,-2);return 0;}
if(mode)cri_report_error(1,D_089515F4);
for(i=0;i<40;i++){p=&crifs_stream_pool[i];if(!p->active)break;}
if(i==40){cri_report_error(0,D_08951630);return 0;}
cri_zero_memory(p,40);
crifs_build_full_path(path,256,name);
offset=crifs_resolve_binder(path,&amount);
if(cri_loader_create(&p->loader)){cri_report_error(0,D_08951664);goto close;}
if(cri_loader_prepare_path(p->loader,offset,amount))goto fail2;
if(cri_loader_set_priority(p->loader,3)){cri_report_error(0,D_089516B4);goto close;}
cri_loader_set_auto_close(p->loader,0);
cri_loader_read_range(p->loader,0LL,0LL,0,0LL);
p->position=-1LL;p->c=-1;p->active=1;p->flag2=0;
p->pos=0;p->word20=0;p->word1c=0;p->flag1=0;
while(!crifs_poll_open_size(p)){cri_fs_service();cri_thread_delay_ms(1);}
cri_loader_get_status(p->loader,&status);
if(status==3){crifs_close(p);return 0;}return p;
close:
crifs_close(p);return 0;
fail2:cri_report_error(0,D_0895168C);goto close;
}
