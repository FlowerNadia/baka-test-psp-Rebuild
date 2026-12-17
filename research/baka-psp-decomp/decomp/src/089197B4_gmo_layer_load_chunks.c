typedef struct {s16 type;u16 start;u32 length;u32 offset;} Chunk;
typedef struct {void *resource;u32 a,flags,b,c;u32 x,y,z;u8 pad[24];u32 value;void *extra;u8 matrix[64];} Model;
extern void *gmo_alloc_pool0(s32);extern void *gmo_layer_retain_or_clone(Model*,s32);extern void gmo_layer_clear_contents(void);extern void gmo_layer_set_texture_id(Model*,u32);extern void gmo_layer_set_type(Model*,u32);extern void gmo_mat4_copy(void*,void*);extern void *gmo_uv_transform_copy(void*,void*);
s32 gmo_layer_load_chunks(Model *p,Chunk *file){s32 result=0;u8 *end,*cur,*data,*start;
if(!p)return 0;if(!file)return 0;{gmo_layer_clear_contents();end=(u8*)file+file->length;start=end;if(file->type>=0)start=(u8*)file+file->offset;cur=start;
while(cur<end){u16 type=((Chunk*)cur)->type;data=cur+8;if((s16)type>=0)data=cur+((Chunk*)cur)->start;
switch(type&0x7fff){
case 0x91:gmo_layer_set_texture_id(p,*(u32*)data);break;
case 0x92:gmo_layer_set_type(p,*(u32*)data);break;
case 0x94:p->x=((u32*)data)[0];p->y=((u32*)data)[1];p->z=((u32*)data)[2];break;
case 0x98:gmo_uv_transform_copy(p->matrix,data);p->flags|=1;break;
case 0x99:p->value=*(u32*)data;break;
case 0x9a:if(!p->extra){p->extra=gmo_alloc_pool0(64);if(p->extra)gmo_mat4_copy(p->extra,data);}break;
}
cur+=((Chunk*)cur)->length;}
p->resource=gmo_layer_retain_or_clone(p,512);result=p->resource!=0;}return result;}