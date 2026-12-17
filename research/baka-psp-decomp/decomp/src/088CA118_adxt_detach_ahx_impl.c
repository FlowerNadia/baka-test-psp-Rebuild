extern s32 adxt_stop_player(void*),ahx_stream_finish(void),adx_report_error(char*);
extern void adx_service_lock_type_1(void),adx_service_unlock_type_1(void),ahx_stream_reset(void*),ahx_stream_destroy(void*);
extern char D_0894E7B4[];
s32 adxt_detach_ahx_impl(void*a){void*p,*q;s32 r;
if(!a)return adx_report_error(D_0894E7B4);
r=adxt_stop_player(a);p=*(void**)((char*)a+4);p=*(void**)((char*)p+4);q=*(void**)((char*)p+0xB8);
if(q){adx_service_lock_type_1();ahx_stream_reset(q);ahx_stream_destroy(q);*(void**)((char*)p+0xB8)=0;adx_service_unlock_type_1();r=ahx_stream_finish();}
return r;}