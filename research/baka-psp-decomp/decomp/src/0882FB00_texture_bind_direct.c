typedef struct {void *unused; s32 (*alloc)(s32,s32,void*);} Ops;
extern Ops game_heap_api;
void gmo_heap_alloc_callback(s32 a){game_heap_api.alloc(a,0,&game_heap_api);}
extern void texture_bind_resolved(void*,s32,s32,s32,s32);
void texture_bind_direct(void*a,s32 b,s32 c){texture_bind_resolved(a,*(s32*)a,*(s32*)((u8*)a+20),b,c);}
extern void texture_ram_address(u32);
void texture_ram_address_at_row_offset(void*a){u32 n=*(u16*)((u8*)a+26)**(u16*)((u8*)a+28);u16 t=*(u16*)((u8*)a+20);if(t==4)n>>=1;else if(t==3)n*=4;texture_ram_address(*(u32*)((u8*)a+12)+n);}
extern s32 texture_vram_address(s32);
extern void libc_copy_bytes(s32,s32,s32),sceKernelDcacheWritebackInvalidateRange(s32,s32);
s32 texture_slot_upload(s32 a,s32 b,s32 c){s32 p=texture_vram_address(a);libc_copy_bytes(p,c,b);sceKernelDcacheWritebackInvalidateRange(p,b);return p;}