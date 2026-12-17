/* identical to movie_reader_create (matched), with its names changed by decompdecomp */
typedef struct Stream Stream;
typedef struct { void *reserved[6]; void (*read)(Stream*,s32,s32,void*); void (*give)(Stream*,s32,void*); void (*take)(Stream*,s32,void*); } StreamOps;
struct Stream { StreamOps *ops; };
typedef struct { s32 active; char pad[0x2D0]; s32 count; Stream *stream; char pad2[0x20]; void *handle; char pad3[8]; s32 volume; } Sound;
extern Sound movie_player;
extern s32 cri_loader_create_internal(void*,s32);
extern void movie_audio_set_gain(void*,s32);
extern void movie_tick_clock(Sound*);
void cri_loader_create_primary(void *p) { cri_loader_create_internal(p,0); }
void movie_set_volume(Sound *p,s32 vol) { vol=vol<0?vol:0; vol=vol > -960?vol:-960; p->volume=vol; if(p->handle) movie_audio_set_gain(p->handle,vol); }
void movie_release_frame(Sound *p) { struct {void *data; u32 size;} chunk; Stream *s=p->stream; s->ops->read(s,2,0x7FFFFFFF,&chunk); if(chunk.size<32) s->ops->give(s,2,&chunk); else {p->count--;s->ops->take(s,0,&chunk);} }
s32 movie_clock_server(void) { if(movie_player.active) movie_tick_clock(&movie_player); return 0; }