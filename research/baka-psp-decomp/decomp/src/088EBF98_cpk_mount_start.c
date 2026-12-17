typedef union {s32 w[88]; s64 q[44];} Mount;
typedef struct {s32 value; s32 pad4; s64 start; s32 pad10[2];s32 handle;} Info;
extern char D_08952770[];
extern s32 cri_binder_file_info_has_handle(Info*),cpk_mount_create_loader(Mount*),cpk_mount_preflight_disabled_stub(Mount*);
extern void cpk_mount_close_loader(Mount*,s32),cpk_mount_release_tables(Mount*),cpk_bind_step(Mount*);
extern void cpk_toc_init(void*),cpk_itoc_init(void*),cpk_gtoc_init(void*),cpk_gtoc_init_alignment_override(void*),cpk_header_reset_table_ranges(void*),cpk_analyzer_init(void*),cri_report_error(s32,char*);
s32 cpk_mount_start(Mount *p,s32 h,Mount *info){
 s32 state=p->w[0];
 if((state==18)|(~state==0)){p->w[0]=0;cpk_mount_release_tables(p);state=p->w[0];}
 if(state!=0){cri_report_error(0,D_08952770);return 0;}
 cpk_mount_close_loader(p,0);
 p->w[87]=0;p->q[42]=0;
 if(cri_binder_file_info_has_handle((Info*)info)!=0){p->q[41]=info->q[1];p->w[80]=info->w[0];{s32 h2=info->w[6];p->w[79]=1;p->w[86]=h2;}}
 else {p->w[86]=h;p->q[41]=0;p->w[80]=0;p->w[79]=0;}
 cpk_analyzer_init((u8*)p+0x20);cpk_header_reset_table_ranges((u8*)p+0x28);cpk_toc_init((u8*)p+0xB8);cpk_gtoc_init((u8*)p+0xC4);cpk_gtoc_init_alignment_override((u8*)p+0x130);cpk_itoc_init((u8*)p+0x10C);
 if(cpk_mount_create_loader(p)!=0)return 0;
 { s32 result=cpk_mount_preflight_disabled_stub(p);
 if(result!=1)p->w[0]=3;else p->w[0]=result;}
 cpk_bind_step(p);return 1;
}