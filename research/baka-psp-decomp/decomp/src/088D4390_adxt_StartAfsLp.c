typedef struct {u8 pad[0x94];s32 handle;u8 pad98[0x14];s32 mode;} AdxtStart;
extern void adx_enter_noop(void),adx_leave_noop(void);
extern void lsc_stop(s32),lsc_set_seamless_loop(s32,s32),adxt_start_queue_internal(void*);
extern void adx_report_error(char*),adx_report_error_pair(char*,void*),adx_format_afs_id_pair(s32,u32,void*,s32);
extern s32 adxf_get_member_info(s32,u32,s32,s32*,s32*,s32*);
extern s32 adxf_get_partition_path(s32);
extern s32 lsc_enqueue_file_range(s32,s32,s32,s32,s32);
extern char D_0894FC8C[],D_0894FCB8[],D_0894FCE0[];
static void entry(AdxtStart*p,s32 id,u32 n){
char buf[16];struct{volatile s32 a,b,c;}out;s32 h=p->handle;
if(!p){adx_report_error(D_0894FC8C);return;}
if(!adxf_get_member_info(id,n,p->mode,&out.a,&out.b,&out.c)){s32 v=adxf_get_partition_path(id);s32 a=out.a,b=out.b,c=out.c;lsc_enqueue_file_range(h,v,a,b,c);}
else{adx_format_afs_id_pair(id,n,buf,16);adx_report_error_pair(D_0894FCB8,buf);}
}
void adxt_StartAfsLp(AdxtStart*p,s32 id,u32 n){
s32 h;adx_enter_noop();
if(((p==0)|(id>0))||n>0x10000U){adx_report_error(D_0894FCE0);}
else{h=p->handle;lsc_stop(h);entry(p,id,n);lsc_set_seamless_loop(h,1);adxt_start_queue_internal(p);}adx_leave_noop();
}