extern void adxstmf_set_sector_position(s32,s32);
extern s32 adxstmf_get_sector_position(s32),adxstmf_get_size_bytes(s32);
extern s32 sceKernelWaitSema(s32,s32,void*);
extern s32 sceKernelSignalSema(s32,s32);
s32 movie_reader_seek_sectors(s32 a,s32 b,s32 mode){s32 n;if(mode==0)adxstmf_set_sector_position(a,b);else if(mode==1){n=adxstmf_get_sector_position(a);adxstmf_set_sector_position(a,n+b);}else if(mode==2){n=(adxstmf_get_size_bytes(a)+2047)/2048;adxstmf_set_sector_position(a,n+b);}return 0;}
s32 movie_audio_free_slots(s32*a) { s32 used=a[10];s32 cap=a[12];return cap-used; }
s32 movie_audio_commit_slot(s32*a) { sceKernelWaitSema(a[1],1,0);a[10]++;sceKernelSignalSema(a[1],1);a[8]=(a[8]+1)%a[12];return 0; }
s32 movie_audio_get_queue_timestamp(s32*a,volatile s32*b) { *b=a[15];return 0; }