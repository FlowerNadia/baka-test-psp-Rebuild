typedef struct {s32 pad0,handle;char pad8[0x138];s32 stream,pad144;u64 base,offset;s32 size;} Reader;
extern void cri_loader_get_io_handle(s32,s32*);
extern void cri_loader_load_with_handle(s32,s32,s32,u64,u64,s32,u64);
extern void cri_loader_load_path(s32,s32,s32,u64,u64,s32,u64);
void cpk_mount_submit_read(Reader*a,s32 b,u64 c){s32 *slot=&a->stream;s32 stream=*slot;if(stream || (cri_loader_get_io_handle(a->handle,slot),stream=*slot)){cri_loader_load_with_handle(a->handle,stream,a->size,a->base+a->offset,c,b,c);}else{cri_loader_load_path(a->handle,0,a->size,a->base+a->offset,c,b,c);}}