typedef struct Chunk {s16 tag;u16 offset;u32 size;u32 first;} Chunk;
typedef struct {u8 pad[16];Chunk*root;s32 a,b;Chunk**list1;Chunk**list2;s32 count1,count2;f32 x,y,z;u32 value;} ChunkState;
extern void gmo_motion_clear_contents(ChunkState*);
extern s32 gmo_copy_pool0_array(Chunk**,void*,u32);
extern s32 gmo_count_children(Chunk*,s32);
extern s32 gmo_replace_array(Chunk***,u32);
static inline s32 copy_chunk(Chunk *input,Chunk **out,u32 size){return gmo_copy_pool0_array(out,input,size);}
s32 gmo_motion_load_chunks(ChunkState *o,Chunk *input){
Chunk *root;u8 *end;u32 n,m;s32 result;
if(!o){result=0;}else if(!input){result=0;}else {gmo_motion_clear_contents(o);
if(!copy_chunk(input,&o->root,input->size)){result=0;}else {
root=o->root;root->tag=1;
n=gmo_count_children(root,0xB3);
m=gmo_count_children(root,0xC);
if(gmo_replace_array(&o->list1,n*4))gmo_replace_array(&o->list2,m*4);
end=(u8*)root+root->size;
root=(Chunk*)((u8*)root+(root->tag<0?root->size:root->first));
while((u8*)root<end){
void *d=(u8*)root+(root->tag<0?8:root->offset);
switch(root->tag&0x7fff){
case 0xB1:o->x=((f32*)d)[0];o->y=((f32*)d)[1];break;
case 0xB2:o->z=*(f32*)d;break;
case 0xB3:o->list1[o->count1++]=root;break;
case 0xB4:o->value=*(u32*)d;break;
case 0xC:o->list2[o->count2++]=root;break;
}
root=(Chunk*)((u8*)root+root->size);
}
result=1;
}}return result;
}