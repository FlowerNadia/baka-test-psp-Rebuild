void adxstmf_close_async(s32);void adxstmf_stop_async(s32);void adxstmf_open_range_async(s32,s32,s32,s32,s64);void adxstmf_set_boundary_sector(s32,s32);s32 adxstmf_get_state(void);
extern u32 D_0895D3C0[];
void movie_reader_open_range(s32 a,s32 b,s32 c,s32 d,s32 e){adxstmf_close_async(a);adxstmf_open_range_async(a,b,c,d,__builtin_allegrex_mult(e,0x800));adxstmf_set_boundary_sector(a,e);}
void movie_reader_request_stop(s32 a){adxstmf_stop_async(a);adxstmf_close_async(a);}
s32 movie_reader_has_error(void){u32 r=adxstmf_get_state();r^=4;return r<1;}
s32 movie_audio_set_gain(u32*a,s32 b){a[19]=(*(D_0895D3C0-b)<<15)>>8;return 0;}