typedef struct { u8 pad[12]; u16 color; u16 padE; s32 format; s32 bank; u32 count; s32 offset; } DrawState;
extern DrawState render_vertex_state;
extern u8 render_vertex_banks[],D_9C400[];
s32 sceKernelDcacheWritebackRange(void*,s32);
void sceGuDrawArray(s32,s32,s32,void*,void*);
static inline void draw_impl(s32 mode,s32 n,s32 *saved_indices,s32 *src,u32 count,s32 direct) {
s32 *indices;u8 selector=direct;s32 bytes=0;
s32 *start=(s32*)(render_vertex_state.bank*(s32)D_9C400+render_vertex_state.offset*4+render_vertex_banks);
u32 i;s32 *dst;s32 *p;
if(render_vertex_state.count<10000) {
if(selector==1) start=src;
else {
indices=src;src=start;
for(i=0;i<count;i++){
*src++=*indices++;*src++=*indices++;*src++=*indices++;*src++=render_vertex_state.color;indices=(s32*)((u8*)indices+4);
if(++render_vertex_state.count>=10000)return;
render_vertex_state.offset+=4;bytes+=16;
}
if(sceKernelDcacheWritebackRange(start,bytes)<0)return;
}
if(saved_indices && sceKernelDcacheWritebackRange(saved_indices,n*2)<0)return;
sceGuDrawArray(mode,render_vertex_state.format,n,saved_indices,start);}
}
void submit_vertex_batch(s32 *src,s32 *indices,u32 count,s32 n,s32 mode,s32 direct){draw_impl(mode,n,indices,src,count,direct);}