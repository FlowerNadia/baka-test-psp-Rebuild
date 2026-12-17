extern s32 adx_requested_server_mode,adx_group4_thread_priority;
extern void adx_finish_service_threads(void),adx_set_server_mode(s32);
s32 adx_finish_server_mode(void){s32 r=1;switch(adx_requested_server_mode){case 1:break;case 0:case 2:adx_finish_service_threads();break;default:r=0;break;}adx_group4_thread_priority=-1;adx_set_server_mode(-1);return r;}
typedef struct {u8 x,type;u16 pad;void *p;} Obj;
extern s32 adxb_get_ainf_length(void *),adxb_get_ainf_pan(void *,s32);
s32 adxsjd_get_ainf_pan(Obj *p,s32 a){if(adxb_get_ainf_length(p->p)>0){if((u8)(p->type-2)<2)return adxb_get_ainf_pan(p->p,a);}return -128;}
extern void adxb_get_version_revision(void *,s32,s32);
s32 adxsjd_get_version_revision(Obj *p,s32 a,s32 b){if((u8)(p->type-2)<2){adxb_get_version_revision(p->p,a,b);return 1;}return 0;}
extern void adx_set_output_config(void *),adx_get_output_config(void *),psprna_configure_output(s32,s32,s32,s32);
void adx_configure_psp_output(void *p){s32 v[6];adx_set_output_config(p);adx_get_output_config(v);psprna_configure_output(v[0],v[1],v[4],v[5]);}