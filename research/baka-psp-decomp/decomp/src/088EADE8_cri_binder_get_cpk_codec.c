extern s32 libc_cstring_length(const char*);
s32 cri_path_has_edat_suffix(const char*a){s32 n=libc_cstring_length(a);a+=n;s32 r=0; s32 x=0;if(n>=5){char dot=a[-5],e=a[-4],d=a[-3],v=a[-2],t=a[-1];if((dot=='.')&&((e=='e')|(e=='E'))&&((d=='d')|(d=='D'))&&((v=='a')|(v=='A')))x=((t=='t')|(t=='T'));r=x;}return r;}
typedef struct{char pad[24];s32 kind;char pad1[32];s32*sub;}Obj;
Obj*cri_binder_lookup_bind_id(void);
s32 cri_binder_get_cpk_file_count(void){s32 r=0;Obj*p=cri_binder_lookup_bind_id();if(p){if(p->kind==4)r=p->sub[39];}return r;}
s32 cri_binder_get_cpk_codec(void){s32 r=0;Obj*p=cri_binder_lookup_bind_id();if(p){if(p->kind==4)r=p->sub[48];}return r;}
void cri_report_error(s32,const char*);void cri_allocator_free(s32,s32);extern char D_089525D4[];extern s32 D_08AE7054;
void cri_binder_free_work(s32 a){if(!D_08AE7054)cri_report_error(0,D_089525D4);else cri_allocator_free(D_08AE7054,a);}