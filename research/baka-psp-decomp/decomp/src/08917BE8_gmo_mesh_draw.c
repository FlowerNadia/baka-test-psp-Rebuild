typedef struct Dispatch {s32 p0,p4;u32 flags; void *handler;s32 key,a14,a18,p1c,a20,a24;u32 mask;s32 p2c;char payload[1];} Dispatch;
typedef struct Target {char pad[0x54];u32 flags,mask;} Target;
extern void gmo_bind_cached_bone_matrices(void*,s32,s32,s32);
extern void gmo_set_patch_division_layer(s32,void*);
extern void *gmo_get_material(Target*,s32);
extern s32 gmo_material_get_pass_count(void*);
extern s32 gmo_apply_cached_material_pass(void*,Target*,s32);
extern void gmo_set_render_flag_layer(s32,s32,s32),gmo_flush_pending_state(void);
extern void emit_ge_jump(void*),apply_chunk_updates(Dispatch*,void*);
extern void (*D_08AEA600)(Dispatch*,void*);
void gmo_mesh_draw(Dispatch*a,Target*b,void*c,void*d,void *flags){
s32 i,n;void *obj;u32 bm,am,m;
if(!a)return;
bm=b->mask; am=a->mask; m=am & bm;
if(!(m&0xFFFF))return;
m=__builtin_allegrex_ins(m,0,0,16);
if(!m)return;
i=0;
gmo_bind_cached_bone_matrices(c,(s32)b,a->a14,a->a18);
gmo_set_patch_division_layer(1,(a->flags&1)?a->payload:0);
obj=gmo_get_material(b,a->key);n=gmo_material_get_pass_count(obj);if(!((u32)flags&4))n=1;
flags=a->handler;
for(i=0;i<n;i++){m=gmo_apply_cached_material_pass(obj,b,i);if(m){gmo_set_render_flag_layer(2,a->a20,a->a24);gmo_flush_pending_state();if(!flags)apply_chunk_updates(a,d);else emit_ge_jump(flags);}}
if(b->flags&0x100){if(D_08AEA600)D_08AEA600(a,d);}
}
