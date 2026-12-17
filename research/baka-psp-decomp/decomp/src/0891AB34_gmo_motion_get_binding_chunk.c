void gmo_motion_set_weight(f32 *a,f32 v) { if(a) { if(v<0.0f) v=0.0f; a[16]=v; } }
typedef struct {char pad[0x1c]; s32 *items; s32 pad20; s32 count;} TableAB;
s32 gmo_motion_get_binding_chunk(TableAB*p,s32 i){s32 r;i&=4095;r=0;if(p){s32 v=0;if(i<p->count)v=p->items[i];r=v;}return r;}
s32 gmo_motion_get_binding_count(s32 *p) { if(!p) return 0; return p[9]; }
s32 gmo_motion_get_owner(s32 *p){s32 r=0;if(p)r=p[2];return r;}