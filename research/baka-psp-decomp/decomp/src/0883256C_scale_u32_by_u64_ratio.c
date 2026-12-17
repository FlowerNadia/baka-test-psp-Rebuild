extern s32 sceKernelGetSystemTime(u64*);
extern u64 __muldi3(u64,u64);
extern u64 __udivdi3(u64,u64);
extern u64 D_0893C078,D_0893C080;
extern void memset(void*,s32,u32);
extern void movie_init(void*);
extern void movie_post_init_noop(void);
extern char movie_playback_state[];
s32 system_time_low32(void){u64 t;sceKernelGetSystemTime(&t);return (u32)t;}
u64 scale_u32_by_u64_ratio(u32 t){return __udivdi3(__muldi3(t,D_0893C078),D_0893C080);}
s32 palette_step_channel(s16 a,s16 b,u8 step){s16 v=a;if(b<v){v-=step;if(v<b)v=b;}else if(v<b){v+=step;if(b<v)v=b;}return (u8)v;}
void movie_init_state(void){memset(movie_playback_state,0,160);*(s32*)(movie_playback_state+20)=1;*(s32*)(movie_playback_state+28)=0;movie_init(movie_playback_state+16);movie_post_init_noop();}
