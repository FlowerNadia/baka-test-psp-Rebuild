extern void (*game_heap_api[])(s32,s32);
void gmo_heap_alloc_callback(s32 a){game_heap_api[1](a,0);}
extern u8 group7_anim_state[];extern s32 group7_anim_load_step(void),group7_anim_advance_or_skip(u8);extern void group7_anim_configure(s32,s32,s32,s32),audio_stop_channel(s32),group7_anim_release(void);
s32 group7_anim_play_step(u8 a){switch((s32)group7_anim_state[5]){case 0:if(group7_anim_load_step())group7_anim_state[5]++;break;case 1:if(group7_anim_advance_or_skip(a)){audio_stop_channel(3);group7_anim_release();group7_anim_state[5]++;}break;default:group7_anim_configure(0,0,0,0);return 1;}return 0;}
extern u8 *D_0895A430,*D_0895A434;
typedef struct {s32 offset;u8 pad[16];s32 palette;u16 has_palette;u8 pad1a[6];s32 flags;} Texture;
extern void texture_bind_resolved(Texture*,void*,void*,s32,s32);
void texture_bind_with_offsets(Texture*a,s32 b,s32 c){u16 has=a->has_palette;s32 flags=a->flags;s32 data=a->offset;u8 *pal=0,*base;if(has){pal=(u8*)a->palette;if(flags&2)pal=(s32)pal+D_0895A430;else pal=(s32)pal+D_0895A434;}if(flags&1)base=D_0895A430+0xc000;else base=D_0895A434;texture_bind_resolved(a,data+base,pal,b,c);}