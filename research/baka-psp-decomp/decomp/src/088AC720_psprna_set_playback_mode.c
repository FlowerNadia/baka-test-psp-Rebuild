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
s32 psprna_set_playback_mode(RNAState *p,s32 mode) { s32 r; s32 i; RNAChild **q; p->mode=mode; if(mode!=1) { r=pspm_stop_player(p->handle); p->flag32=1; p->mode=0; } else { s32 n=p->count; p->value=0; i=0; if(n>0) { q=p->children; do { RNAChild *c=*q; ++i; ++q; c->vt->reset(c); }while(i<p->count); } r=pspm_start_player(p->handle); } return r; }
s32 psprna_set_volume(RNAState *p,s32 v) { s32 i; s32 r=-999; s32 *q; v=v<0?v:0; v=v>r?v:r; i=0; p->volume=v; if(p->channels>0) { q=&D_0895D3C0[-v]; do { r=pspm_set_channel_volume(p->handle,i++,*q); }while(i<p->channels); } return r; }