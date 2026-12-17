extern void memset(void*,s32,s32);
void ahx_synthesis_clear(void*p){memset(p,0,0x814);}
typedef struct Obj {u8 z; s8 active;u8 z2; s8 count; s32 z4;void *a,*b;void *items[33]; void *owned;u8 pad98[0x118];s32 state;u8 pad1b4[0x30];s32 kind;} Obj;
extern void aixp_stop_tracks(Obj*);extern void adxstmf_stop_async(void*);extern void aix_demux_stop(void*);extern void aixp_lock(void);extern void aixp_unlock(void);extern s32 aixp_report_error(char*);
extern char D_0894E87C[];
typedef struct V {void (*f[4])(void*);} V;
void aixp_stop_impl(Obj*p){if(!p){aixp_report_error(D_0894E87C);return;} {aixp_stop_tracks(p);if(p->b)adxstmf_stop_async(p->b);aixp_lock();if(p->a)aix_demux_stop(p->a);if(p->kind==2){void*q=p->owned;p->owned=0;if(__builtin_expect(q!=0,0))(*(V**)q)->f[3](q);}p->owned=0;p->active=0;p->state=0;aixp_unlock();}}
extern void adxt_destroy_player(void*);extern void adxt_set_pause(void*,s32);
void aixp_destroy_track_handles(Obj*p){s32 i;for(i=0;i<p->count;i++){void*q=p->items[i];if(__builtin_expect(q!=0,0)){p->items[i]=0;adxt_destroy_player(q);}}}
void aixp_pause_tracks(Obj*p,s32 n){s32 i;for(i=0;i<p->count;i++){void*q=p->items[i];if(__builtin_expect(q!=0,0))adxt_set_pause(q,n);}}
