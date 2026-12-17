extern s32 adxt_init_refcount,adxt_group5_server_id,adxt_group4_server_id;
extern char D_08949C24[],D_08949C50[];
typedef struct {s8 active;u8 pad[195];} ADXTSlot;
extern ADXTSlot adxt_handle_pool[16];
extern void adxt_destroy_all_players(void),adx_output_finish(void),adxf_finish(void),adxstmf_finish(void),lsc_finish(void),adx_lock_type_1(void),svm_finish(void),adxsjd_finish(void),adx_error_finish(void),sjmem_finish(void),sjrbf_finish(void),sjuni_finish(void),adx_unlock_type_1(void),adx_release_runtime_ref(void);
extern void SVM_DelCbSvr(s32,s32),svm_report_error(char*),adxt_destroy_player(ADXTSlot*);
void ADXT_Finish(void){
ADXTSlot *p,*end;
if(adxt_init_refcount<=0){svm_report_error(D_08949C50);return;}
if(--adxt_init_refcount!=0)return;
adxt_destroy_all_players();adx_output_finish();adxf_finish();adxstmf_finish();lsc_finish();adx_lock_type_1();
SVM_DelCbSvr(2,1);SVM_DelCbSvr(4,adxt_group4_server_id);SVM_DelCbSvr(5,adxt_group5_server_id);
svm_finish();adxsjd_finish();adx_error_finish();sjmem_finish();sjrbf_finish();sjuni_finish();adx_unlock_type_1();adx_release_runtime_ref();
p=adxt_handle_pool;end=p+16;for(;(s32)p<(s32)end;p+=8){{ADXTSlot *q=p+0;if(q->active){svm_report_error(D_08949C24);adxt_destroy_player(q);}}{ADXTSlot *q=p+1;if(q->active){svm_report_error(D_08949C24);adxt_destroy_player(q);}}{ADXTSlot *q=p+2;if(q->active){svm_report_error(D_08949C24);adxt_destroy_player(q);}}{ADXTSlot *q=p+3;if(q->active){svm_report_error(D_08949C24);adxt_destroy_player(q);}}{ADXTSlot *q=p+4;if(q->active){svm_report_error(D_08949C24);adxt_destroy_player(q);}}{ADXTSlot *q=p+5;if(q->active){svm_report_error(D_08949C24);adxt_destroy_player(q);}}{ADXTSlot *q=p+6;if(q->active){svm_report_error(D_08949C24);adxt_destroy_player(q);}}{ADXTSlot *q=p+7;if(q->active){svm_report_error(D_08949C24);adxt_destroy_player(q);}}}
}