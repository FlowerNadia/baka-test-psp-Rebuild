typedef struct { s32 unk; void(*fn)(void*,s32); } Dev;
extern Dev*cvfs_register_device_interface(char*,void*);
extern void cvfs_forward_device_error(void);
extern void(*D_08ADAD2C)(s32,char*,s32); extern s32 D_08ADAD30;
extern char D_0894A980[],D_0894A9A4[],D_0894A9C8[];
void cvfs_add_device(char*name,void*iface){Dev*p;if(!name){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A9C8,0);return;} if(!iface){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A9A4,0);return;} p=cvfs_register_device_interface(name,iface);if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A980,0);return;}if(p->fn)p->fn(cvfs_forward_device_error,0);}
void ahx_set_flag_0c(s32 *a) { a[3]=1; }
s32 ahx_stream_get_emitted_samples(s32 *a) { return a[11]+a[10]; }
typedef struct FsObj FsObj;
typedef struct { char pad[0x24]; s32 (*test)(FsObj*,s32); } FsVtable;
struct FsObj { FsVtable *vtable; };
typedef struct { void *resource; s32 unk4; s8 unk8,state; char padA[6]; FsObj *obj; } FsState;
extern void ahx_decode_pcm_chunk(FsState*);
extern void ahx_read_stream_header(void*);
extern void ahx_begin_frame(void*);
void ahx_decode_step(FsState *a) { if(a->state==2) ahx_decode_pcm_chunk(a); else if(a->state==1) { if(a->obj->vtable->test(a->obj,1)>=36) { ahx_read_stream_header(a->resource);ahx_begin_frame(a->resource);a->state=2; } } }