/* Re-reading type after the first dispatch removes a saved type lifetime if calls can mutate the record. */
typedef struct AnimGroup {char pad[0x18];void **nodes;s32 gap1c;void **other;char pad24[8];s32 nodeCount;s32 pad30;s32 otherCount;char pad38[0x1C];u32 flags;} AnimGroup;
typedef struct Chunk {s16 type;u16 offset;s32 size;} Chunk;
typedef struct Anim {s32 pad[2];AnimGroup *override;char padC[0x10];Chunk **chunks;void **tracks;s32 count,trackCount;f32 start,end,speed;s32 loop;f32 time,weight;} Anim;
extern f32 D_08956DE4,D_08956DE8;
extern s32 gmo_sample_animation_curve(f32,void*,void*);
extern void gmo_bone_apply_channel(void*,s32,s32,void*,s32,f32),gmo_material_apply_channel(void*,s32,s32,void*,s32,f32);
static inline void *track7(void **tracks,s32 index){return tracks[index];}
void animation_update_and_apply(Anim *p,AnimGroup*g,s32 flags,f32 dt){
f32 weight,time,old,next,lo,hi;char output[64];s32 i,j,type,ret,loop; s32 typeNode,typeOther;u32 *data;Chunk *c;void *node;
if(!p)return;weight=p->weight;if(weight==0.0f)return;
if(flags&1){
old=p->time;lo=p->start;hi=p->end;loop=p->loop;next=old+p->speed*dt;
if(hi<=next && old<=hi && next!=old){next=hi;if(loop)next=lo;}
else if(next<=lo && lo<=old && next!=old){next=lo;if(loop)next=hi;}
p->time=next;
}
if(!(flags&2))return;
time=p->time;
if(!(g->flags&4)){
next=time+D_08956DE4;
if(next>=0.0f) next=(f32)(s32)next;
else next=(f32)((s32)(next+D_08956DE8)-0x800000);
time=next;
}
if(p->override)g=p->override;
i=0;if(p->count<=0)return;
typeNode=4;typeOther=8;
for(;i<p->count;i++){
c=p->chunks[i];data=(u32*)((char*)c+(c->type<0?8:c->offset));
{u32 idx=data[3]&0xFFF;
if((s32)idx<p->trackCount){
ret=gmo_sample_animation_curve(time,track7(p->tracks,idx),output);
type=__builtin_allegrex_ext(data[0],16,15);
if(type==typeNode){j=data[0]&0xFFF;node=0;if(j<g->nodeCount)node=g->nodes[j];gmo_bone_apply_channel(node,data[1],data[2],output,ret,weight);}
else if(type==typeOther){j=data[0]&0xFFF;node=0;if(j<g->otherCount)node=g->other[j];gmo_material_apply_channel(node,data[1],data[2],output,ret,weight);}
}
}
}
}
