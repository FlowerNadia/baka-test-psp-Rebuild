typedef struct RNAChild RNAChild;
typedef struct RNAVTable { void (*f[5])(RNAChild *); void (*reset)(RNAChild *); } RNAVTable;
struct RNAChild { RNAVTable *vt; };
typedef struct RNAState { s8 active; char pad1[3]; s32 channels; RNAChild *children[2]; void *handle; s32 value; s32 x18,total; s32 balance[2]; s32 volume; s8 flag2c,count; char pad2e[3]; s8 mode,flag32; } RNAState;
extern s32 pspm_stop_player(void *);
extern s32 pspm_start_player(void *);
extern s32 pspm_get_free_samples(void *);
extern s32 pspm_set_channel_volume(void *,s32,s32);
extern void pspm_set_channel_pan(void *,s32,s32);
extern s32 D_0895D3C0[];
s32 psprna_set_playback_mode(RNAState *p,s32 mode) { s32 r; s32 i; RNAChild **q; p->mode=mode; if(mode==1) goto start; r=pspm_stop_player(p->handle); p->flag32=1; p->mode=0; done: return r; start: { s32 n=p->count; p->value=0; i=0; if(n>0) { q=p->children; do { RNAChild *c=*q; ++i; ++q; c->vt->reset(c); } while(i<p->count); } r=pspm_start_player(p->handle); } goto done; }
s32 psprna_get_buffered_samples(RNAState *p) { s32 total=p->total; s32 half=total/2; s32 r; if(total!=p->value) { r=pspm_get_free_samples(p->handle); r=half-r-p->value/2; } else { r=pspm_get_free_samples(p->handle); r=half-r; } return r; }
s32 psprna_set_volume(RNAState *p,s32 v) { s32 i=0,r=-999; s32 *q; s32 n=p->channels; v=v<0?v:0; v=v> -999?v:-999; p->volume=v; if(n>0) { q=&D_0895D3C0[-v]; do { r=pspm_set_channel_volume(p->handle,i++,*q); }while(i<p->channels); } return r; }
void psprna_set_channel_pan(RNAState *p,s32 ch,s32 v) { s32 clamped=v> -15?v:-15; clamped=clamped<15?clamped:15; p->balance[ch]=clamped; pspm_set_channel_pan(p->handle,ch,v); }