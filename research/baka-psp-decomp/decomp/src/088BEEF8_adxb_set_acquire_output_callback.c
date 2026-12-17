void ahx_stream_set_pcm_callback(void*p,s32 a,s32 b){*(s32*)((char*)p+84)=a;*(s32*)((char*)p+88)=b;}
void adxb_set_acquire_output_callback(void*p,s32 a,s32 b){*(s32*)((char*)p+120)=a;*(s32*)((char*)p+124)=b;}
void adxb_set_commit_output_callback(void*p,s32 a,s32 b){*(s32*)((char*)p+128)=a;*(s32*)((char*)p+132)=b;}