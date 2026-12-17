extern void adxf_enter(void),adxf_leave(void);
extern s32 adxf_resolve_member_info(s32,s32,s32,void*,void*,void*,void*);
extern s32 *D_08B23570[];
s32 adxf_get_partition_file_count(s32 a){s32 r;adxf_enter();r=D_08B23570[a][2];adxf_leave();return r;}
s32 adxf_get_member_size_bytes(s32 a,s32 b){s32 v[4];adxf_enter();adxf_resolve_member_info(a,b,0,&v[0],&v[1],&v[2],&v[3]);{s32 r=v[3];adxf_leave();return r;}}
s32 adxf_get_member_info(s32 a,s32 b,s32 c,void*d,void*e,void*f){s32 v[4],r;adxf_enter();r=adxf_resolve_member_info(a,b,c,d,e,f,v);adxf_leave();return r;}
extern char D_0894E3EC[];extern void adx_report_error(const char*);
typedef struct {s8 pad,state;char gap[38];s32 req;} ReadState;
void adxf_set_request_read_sectors(ReadState*p,s32 v){adxf_enter();if(p->state==2)adx_report_error(D_0894E3EC);else p->req=v;adxf_leave();}