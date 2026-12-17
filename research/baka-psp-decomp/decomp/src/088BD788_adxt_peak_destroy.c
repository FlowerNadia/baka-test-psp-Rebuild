extern void(*adxt_ahx_service_callback)(void*);extern void(*adxb_ahx_handle_callback)(void*);
extern void adxt_peak_process_windows(void*),adx_lock_type_1(void),adx_unlock_type_1(void);
void adxb_dispatch_ahx_decode(void*p){adxt_ahx_service_callback(p);}
void adxb_service_ahx_handle(char*p){void*q=*(void**)(p+0xb8);if(__builtin_expect(!q,1))return;adxb_ahx_handle_callback(q);}
void adxt_peak_service(s8*p){if(__builtin_expect(p[1]==2,0))adxt_peak_process_windows(p);}
void adxt_peak_destroy(volatile s32*p){if(p){adx_lock_type_1();p[11]=0;p[0]=0;p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;p[8]=0;p[9]=0;p[10]=0;adx_unlock_type_1();}}