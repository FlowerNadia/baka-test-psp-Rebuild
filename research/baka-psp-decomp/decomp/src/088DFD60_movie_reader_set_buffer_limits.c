extern s32 movie_use_decode_server;extern s32 movie_player[];
extern void adxstmf_set_refill_limits(void*),movie_update(void*);
extern s32 movie_get_status(void*);
extern void movie_reader_request_stop(s32),lsc_set_paused(s32,s32),movie_audio_signal_stop(s32);
extern s32 sceKernelSetEventFlag(s32,s32);
extern void lsc_enqueue_file_range(s32,s32,s32,s32,s32);
void movie_reader_set_buffer_limits(void*a){if(a)adxstmf_set_refill_limits(a);}
s32 movie_decode_server(void){if(movie_use_decode_server==1){if(movie_player[0])movie_update(movie_player);}return 0;}
void movie_request_stop(s32 *a){if(((u32)(a[1]==6)|(u32)(a[1]==0))||a[2])return;a[3]=movie_get_status(a);a[2]=1;movie_reader_request_stop(a[0x1b0/4]);lsc_set_paused(a[0x31c/4],1);if(a[0x5c/4]==1)movie_audio_signal_stop(a[0x2fc/4]);if(!movie_use_decode_server)sceKernelSetEventFlag(a[0x1a8/4],3);}
void movie_enqueue_file(s32*a,s32 b){lsc_enqueue_file_range(a[0x31c/4],b,0,1,0xfffff);}