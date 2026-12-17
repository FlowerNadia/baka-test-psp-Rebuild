typedef struct {u8 pad0[0x18];union {u32 flags;struct {u32 low:31;u32 dirty:1;}bits;} state;u8 pad1[0x18];s32 mode;u8 pad2[0xb8];f32 matrix[16];f32 extra[16];} RenderObj;
typedef struct {u8 pad[0x14];u32 flags;u8 pad2[0xb8];f32 matrix[16];} RenderModel;
extern void gmo_set_world_matrix_layer(s32,void*);
extern void gmo_set_bone_matrix_indices(s32,s32);
extern void gmo_mat4_scale_basis(void*,void*,void*);
void gmo_bone_bind_draw_matrices(RenderObj*p,RenderModel*q,s32 a,s32 b){
if(!p)return;if(p->mode)goto direct;
{f32 *m=p->matrix;u32 flags=p->state.flags;if((s32)flags<0){flags=__builtin_allegrex_ins(flags,0,31,1);p->state.flags=flags;gmo_mat4_scale_basis(m,m,p->extra);}q=(q->flags&2)?(RenderModel*)q->matrix:0;gmo_set_world_matrix_layer(1,m);gmo_set_world_matrix_layer(2,q);return;}direct:gmo_set_world_matrix_layer(1,0);gmo_set_world_matrix_layer(2,0);gmo_set_bone_matrix_indices(a,b);}