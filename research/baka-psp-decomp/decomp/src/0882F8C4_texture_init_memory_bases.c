typedef struct {void *unused; s32 (*alloc)(s32,s32);} Ops;
extern Ops game_heap_api;
extern u8 group7_anim_state[];
extern s32 group7_anim_load_step(s32,u8),group7_anim_advance_or_skip(u8);
extern void group7_anim_configure(s32,s32,s32,s32),audio_stop_channel(s32),group7_anim_release(void);
void gmo_heap_alloc_callback(s32 a){game_heap_api.alloc(a,0);}
s32 group7_anim_play_step(u8 a){switch((s32)group7_anim_state[5]){case 0:if(group7_anim_load_step(0,a))group7_anim_state[5]++;break;case 1:if(group7_anim_advance_or_skip(a)){audio_stop_channel(3);group7_anim_release();group7_anim_state[5]++;}break;default:group7_anim_configure(0,0,0,0);return 1;}return 0;}
extern s32 sceGeEdramGetAddr(void);extern u8 D_154000[];extern s32 D_0895A430,D_0895A434;
void texture_init_memory_bases(void){D_0895A430=sceGeEdramGetAddr()+(s32)D_154000;D_0895A434=game_heap_api.alloc(0x100000,0);}
typedef struct {s32 offset;u8 pad[16];s32 palette;u16 has_palette;u8 pad1a[6];s32 flags;} Texture;
extern void texture_bind_resolved(Texture*,s32,s32,s32,s32);
void texture_bind_with_offsets(Texture*a,s32 b,s32 c){s32 flags=a->flags;s32 data=a->offset;s32 pal=0;if(a->has_palette){pal=a->palette;if(flags&2)pal+=D_0895A430;else pal+=D_0895A434;}if(flags&1)data+=D_0895A430+0xc000;else data+=D_0895A434;texture_bind_resolved(a,data,pal,b,c);}