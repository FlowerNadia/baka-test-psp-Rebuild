extern s32 cri_binder_bind_cpk_internal(s32,s32,void*,s32,s32,s32,s32);
extern s32 cri_binder_format_member_id(s32,s32,void*);
extern void *cri_binder_lookup_bind_id();
extern s32 cpk_mount_enable_table_checks(s32);
extern void cri_report_error(s32,char*);
extern void cri_report_error_code(s32,char*,s32);
extern char D_08951FDC[],D_08951FE8[],D_08952004[];
extern void cri_binder_find_path(s32,s32,void*,s32);
extern void cri_binder_build_source_path(void*,s32,s32,s32);
extern s32 libc_cstring_length(s32);
#define W(p,n) (*(s32*)((char*)(p)+(n)))
s32 cri_binder_bind_cpk_path(s32 a,s32 b,void*c,s32 d,s32 e,s32 f){return cri_binder_bind_cpk_internal(a,b,c,d,e,f,1);}
s32 cri_binder_bind_cpk_id(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f){s32 v[4];s32 r;if(!cri_binder_format_member_id(b,c&65535,v))return -1;r=cri_binder_bind_cpk_internal(a,b,v,d,e,f,1);return r;}
s32 cri_binder_enable_cpk_table_checks(void){void*p=cri_binder_lookup_bind_id();char*s; s32 r,t;
if(p){t=W(p,60);s=D_08951FE8;if(!((W(p,28)!=2)|(t==0))){s=D_08952004;r=0;if(!cpk_mount_enable_table_checks(t+32))goto err;}else{err:cri_report_error(0,s);r=-1;}}
else{cri_report_error_code(0,D_08951FDC,-2);r=-2;}return r;}
s32 cri_binder_prepare_aux_source(s32 a,s32 b,void*c,s32 d){void*q=(char*)c+8;void*p;s32 r;cri_binder_find_path(a,b,q,0);p=cri_binder_lookup_bind_id(W(c,36));if(p && (r=d,(u32)(W(p,24)-4)<2)){W(c,0)=2;W(c,48)=0;W(c,40)=W(c,32);}else{W(c,0)=1;W(c,40)=d;cri_binder_build_source_path(q,b,d,256);r=d+libc_cstring_length(W(c,40))+1;}return r;}