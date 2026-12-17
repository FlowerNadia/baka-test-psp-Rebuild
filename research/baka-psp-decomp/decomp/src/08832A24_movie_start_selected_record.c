typedef struct {s32 a; s16 kind;u16 volume; s32 flag;u8 pad[8]; s32 x,y;u8 pad2[20];s32 n,size;} MovieInfo;
typedef struct {s32 type,total,x,y,mode,size,buffer,work,unk;} MovieConfig;
typedef struct {u8 pad[8];u8 active;u8 p9[3];s32 handle;u8 p10[32];MovieConfig cfg;u8 p54[44];u8 done,started;u8 p82[14];MovieInfo *info;s32 buffer;} Movie;
extern Movie movie_playback_state;
extern s32 (*game_heap_api[])(s32,s32);
extern char movie_volume_name[],movie_path_buffer[];
extern s32 display_power_tick_enabled;
extern void memset(void*,s32,s32);
extern s32 movie_calculate_work_size(void*);
extern s32 movie_create(void*);
extern void movie_start_file(s32,void*),movie_start_by_id(s32,void*,u16),movie_set_volume(s32,s32),movie_set_paused(s32,s32);
void movie_start_selected_record(s32 unused,s32 arg1) {
MovieConfig *c;Movie *p=&movie_playback_state;
s32 v; s32 one; s32 ready;
if(!p->active){
c=&p->cfg;memset(c,0,36);
one=1;p->handle=0;
p->cfg.type=one;
p->cfg.x=p->info->x;
p->cfg.y=p->info->y;
p->cfg.total=p->info->n*p->info->size;
v=p->info->size;p->cfg.mode=2;p->cfg.size=v;
v=movie_calculate_work_size(c);p->cfg.work=v;
v=game_heap_api[1](v,1);p->buffer=v;p->cfg.buffer=v;
p->handle=movie_create(c);
if(p->info->kind==one){void *dest=movie_path_buffer;s32 h=p->handle;movie_start_file(h,dest);}
else {s32 h=((volatile Movie *)p)->handle;u16 vol=p->info->volume;movie_start_by_id(h,movie_volume_name,vol);}
movie_set_volume(p->handle,arg1);
ready=1;if(p->info->flag)movie_set_paused(p->handle,1);
p->active=ready;p->done=0;p->started=0;display_power_tick_enabled=ready;
}}