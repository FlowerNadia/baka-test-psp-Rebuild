typedef struct{void *a,*b;s8 flags[4];s32 c;void*d;s32 e[10];void *sentinel;s32 tail[2];} AhxObj;
extern s32 ahx_bitreader_bind(void*,void*);
extern void ahx_decoder_bind_reader(void*,void*);
extern s32 acs_default_server;
extern void acs_api_enter_stub(void),acs_api_leave_stub(void),acsvhl_set_attenuation_depth(s32,s32),acsvhl_set_release_duration(s32,s32),acsvhl_enable(s32);
extern s32 acssvr_get_vhl(s32);
void ahx_stream_start(AhxObj *p){p->e[8]=0x7fffffff;p->sentinel=(void*)-1;p->c=0;p->e[2]=0;p->e[3]=0;p->e[4]=0;p->e[5]=0;p->e[6]=0;p->e[7]=0;p->tail[0]=0;p->tail[1]=0;ahx_bitreader_bind(p->b,p->d);ahx_decoder_bind_reader(p->a,p->b);p->flags[1]=1;}
void acs_api_vhl_set_attenuation_depth(s32 a){acs_api_enter_stub();acsvhl_set_attenuation_depth(acssvr_get_vhl(acs_default_server),a);acs_api_leave_stub();}
void acs_api_vhl_set_release_duration(s32 a){acs_api_enter_stub();acsvhl_set_release_duration(acssvr_get_vhl(acs_default_server),a);acs_api_leave_stub();}
void acs_api_vhl_enable(void){acs_api_enter_stub();acsvhl_enable(acssvr_get_vhl(acs_default_server));acs_api_leave_stub();}