typedef struct {int unk0;void *handle;char pad[48];int freq;char pad2[12];int samples;} AdxLocal;
extern int adxt_last_server_frequency;extern char D_0894A2A8[];
extern void adx_enter_noop(void),adx_leave_noop(void),adx_report_error(char *);
extern int adxsjd_get_state(void *),adxsjd_get_sample_rate(void *),adxsjd_get_loop_count(void *),adxsjd_get_samples_per_block(void *);
extern void adxsjd_set_decode_sample_limit(void *,int);
void adxt_SetSvrFreq(AdxLocal *p,int freq){void *h;int rate,n,unit;adx_enter_noop();if(!p){adx_report_error(D_0894A2A8);}else{h=p->handle;p->freq=freq;adxt_last_server_frequency=freq;if(adxsjd_get_state(h)==2){rate=adxsjd_get_sample_rate(h);if(adxsjd_get_loop_count(h)>0)p->samples=(rate/p->freq)*3;else p->samples=((rate/p->freq)*3)/2;unit=adxsjd_get_samples_per_block(h)*2;n=(p->samples+unit)/unit;p->samples=n*unit;adxsjd_set_decode_sample_limit(h,p->samples);}}adx_leave_noop();}