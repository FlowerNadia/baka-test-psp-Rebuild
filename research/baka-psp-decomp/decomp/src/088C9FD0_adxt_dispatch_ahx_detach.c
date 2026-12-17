extern void (*adxt_ahx_detach_callback)(void);
void adxt_dispatch_ahx_detach(void){if(adxt_ahx_detach_callback)adxt_ahx_detach_callback();}
extern void ahx_fetch_allocation_table(s32,void*);
void ahx_query_allocation_table(s32 a,s32 b,void*c){ahx_fetch_allocation_table(0,c);}
typedef struct __attribute__((packed)) {u32 a,b;} Copy8;

extern void adxt_stop_player(void),adx_service_lock_type_1(void),adx_service_unlock_type_1(void),ahx_stream_finish(void);
extern void ahx_stream_reset(void*),ahx_stream_destroy(void*),adx_report_error(char*);
extern char D_0894E7B4[];
void adxt_detach_ahx_impl(void*a){void*p,*q;
if(!a){adx_report_error(D_0894E7B4);return;}
adxt_stop_player();p=*(void**)((char*)a+4);p=*(void**)((char*)p+4);q=*(void**)((char*)p+0xB8);
if(q){adx_service_lock_type_1();ahx_stream_reset(q);ahx_stream_destroy(q);*(void**)((char*)p+0xB8)=0;adx_service_unlock_type_1();ahx_stream_finish();}
}