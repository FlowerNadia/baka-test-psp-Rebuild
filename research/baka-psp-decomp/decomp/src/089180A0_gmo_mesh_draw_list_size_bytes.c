typedef struct {s16 type;u16 offset;s32 size;s32 child;} Chunk;
typedef struct {Chunk *root;char pad[24];void *extra;} ChunkObj;
s32 gmo_mesh_draw_list_size_bytes(ChunkObj *obj) {
char *pos=(char*)obj->root; char *end=pos+((Chunk*)pos)->size; s32 count=1;
pos=pos+(((Chunk*)pos)->type<0?((Chunk*)pos)->size:((Chunk*)pos)->child);
while(pos<end) {
Chunk *c=(Chunk*)pos; s32 *data;
if(c->type<0) data=(s32*)(pos+8); else data=(s32*)(pos+c->offset);
switch(c->type&0x7fff) {
case 0x66:{s32 n=data[3]+5;count+=n;}break;
case 0x68:case 0x6a:count+=9;break;
case 0x69:count=data[3]+count+data[2]*(data[3]-1)+6;break;
}
pos+=c->size;
}
if(obj->extra)count+=6;
return count*4;
}