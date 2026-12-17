typedef struct RenderNode RenderNode;typedef struct RenderGroup RenderGroup;
struct RenderNode {s32 p0[2];RenderGroup *override; s32 pC; RenderNode *owner;s32 p14;u32 flags;s32 *ids;void *state;s32 *matrixIds;char *matrices;s32 count;s32 stateCount;s32 matrixCount;s32 matrixSize;s32 p3C;s32 mask;f32 value;char extra[64];char pad88[0x68];char matrix[64];char params[64];};
typedef RenderNode RenderItem;
struct RenderGroup {char pad[0x14];u32 flags;RenderItem **items;RenderNode **nodes;char pad2[0xC];s32 itemCount;s32 nodeCount;char pad3[0x9C];char matrix[64];};
extern void gmo_mat4_multiply(void*,void*,void*),gmo_mat4_scale_basis(void*,void*,void*);
extern void gmo_set_bone_matrix_array(void*,s32),gmo_set_morph_weights(void*,s32),gmo_set_morph_position(f32),gmo_set_color_multiplier(s32,void*);
extern void gmo_part_draw_meshes(RenderNode*,RenderGroup*,RenderNode*,s32);
void gmo_bone_draw_parts(RenderNode*p,RenderGroup*g,s32 a){
s32 i,j,k;u32 flags;RenderNode *owner;char *m=0;RenderItem *item;RenderNode *child;char *out,*src;
if(!p||!p->mask)return;
flags=p->flags;if(flags&0x400){
 if(flags&0x20000000){
 flags=__builtin_allegrex_ins(flags,0,29,1);p->flags=flags;owner=p->owner;if(g->flags&2)m=g->matrix;
 for(i=0;i<p->matrixCount;i++){flags=i*4+(u32)p->matrixIds;j=*(s32*)flags&0xFFF;
 {u32 offset=j*4;j=j<g->itemCount;if(j){item=*(RenderItem **)(offset+(u32)g->items);src=item->matrix;if(item){flags=item->flags;if((s32)flags<0){flags=__builtin_allegrex_ins(flags,0,31,1);item->flags=flags;gmo_mat4_scale_basis(src,src,item->params);}
 out=p->matrices+i*64;gmo_mat4_multiply(out,src,owner->matrices+i*64);if(m)gmo_mat4_multiply(out,out,m);
 }}}}}
 gmo_set_bone_matrix_array(p->matrices,p->matrixSize);
 flags=p->flags;
}
if(flags&0x300){if(flags&0x100){gmo_set_morph_weights(p->state,p->stateCount);}else gmo_set_morph_position(p->value);flags=p->flags;}
j=flags&0x1000;gmo_set_color_multiplier(1,j?p->extra:0);
if(p->override)g=p->override;
for(k=0;k<p->count;k++){if(__builtin_expect((p->mask>>k)&1,0)){u32 off=k*4;flags=*(s32*)(off+(u32)p->ids)&0xFFF;off=flags*4;flags=(s32)flags<g->nodeCount;child=0;if(flags)child=*(RenderNode**)(off+(u32)g->nodes);gmo_part_draw_meshes(child,g,p,a);}}
}