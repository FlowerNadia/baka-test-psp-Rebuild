typedef struct {u8 pad[16];s32 handle;} Obj;
typedef struct {s16 tag;u16 offset;u32 next;} Chunk;
extern void gmo_texture_clear_handle(void),gmo_notify_texture_loaded(s32*,s32),gim_texture_release(s32);
extern s32 gmo_lookup_texture(s32*),gim_texture_create(s32),gim_texture_retain_or_clone(s32,s32),gim_texture_load_buffer(s32,void*,s32,s32);
s32 gmo_texture_load_chunks(Obj *obj,Chunk *head){
s32 *meta;u8 *data; s32 length;u8 *end;Chunk *p;s32 h;
s32 result=0;if(obj){if(head){
meta=0;gmo_texture_clear_handle();
end=(u8*)head+head->next;data=0;length=0;
p=(Chunk*)end;if(head->tag>=0)p=(Chunk*)((u8*)head+*(u32*)((u8*)head+8));
head=p;while((u32)head<(u32)end){s32 tag=(u16)head->tag;s32 id=tag&0x7fff;s32 *body;tag=(s16)tag;
if(tag<0)body=(s32*)((u8*)head+8);else body=(s32*)((u8*)head+head->offset);
switch(id){case 18:meta=body;break;case 19:length=*body;data=(u8*)(body+1);break;}
head=(Chunk*)((u8*)head+head->next);
}
if(data){h=gim_texture_create(0);if(gim_texture_load_buffer(h,data,length,0)==0)gim_texture_release(h);else {obj->handle=h;gmo_notify_texture_loaded(meta,h);}}
if(!obj->handle)obj->handle=gim_texture_retain_or_clone(gmo_lookup_texture(meta),2);
result=1;}}return result;
}