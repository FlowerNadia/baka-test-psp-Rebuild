typedef struct{ s32 bankSaved,posSaved,bytes,padC;u32 format;s32 bank;u32 count;s32 pos;} G8;
extern G8 render_vertex_state;extern u32 render_vertex_banks[2][160000];
extern void sceKernelMemcpy(void*,const void*,s32);extern void render_prepare_untextured_2d(void);extern s32 sceKernelDcacheWritebackRange(void*,s32);extern void gum_draw_array(s32,s32,s32,void*,void*);
static inline s32 sizeA(s32 a){s32 n=0;if(a)n=3;return n+3;}
static inline s32 vtx_floats(s32 flags){
    s32 v1 = sizeA(flags & 1);
    s32 v2 = 0;
    if (flags & 2) v2 = 2;
    return v1 + v2 + ((flags & 4) != 0);
}
static inline void draw8(s32 fmt,s32 prim,s32 n,void*idx,void*buf){gum_draw_array(prim,fmt,n,idx,buf);}
void render_stage_and_draw_vertices(void*src,void*indices,s32 n,s32 ni,s32 prim,s32 flags,u8 flush){
    u32 total=render_vertex_state.count+n;
    s32 drawN,bytes,fmt,vf2;
    u8*dst;
    if(total<10000){
        dst=(u8*)&render_vertex_banks[render_vertex_state.bank][render_vertex_state.pos];
        drawN=ni;
        if(indices==0)drawN=n;
        render_vertex_state.bankSaved=render_vertex_state.bank;
        render_vertex_state.posSaved=render_vertex_state.pos;
        bytes=n*vtx_floats(flags)*4;
        vf2=vtx_floats(flags);
        render_vertex_state.count=total;
        render_vertex_state.bytes=bytes;
        render_vertex_state.pos+=n*vf2;
        sceKernelMemcpy(dst,src,bytes);
        fmt=0;
        if(flush){render_prepare_untextured_2d();fmt=0;}
        if(indices)fmt=0x1000;
        render_vertex_state.format=fmt|0x19c;
        if(flags&1)render_vertex_state.format|=0x60;
        if(flags&2)render_vertex_state.format|=3;
        if(sceKernelDcacheWritebackRange(dst,bytes)>=0&&(indices==0||sceKernelDcacheWritebackRange(indices,ni*2)>=0)){
            draw8(render_vertex_state.format,prim,drawN,indices,dst);
        }
    }
}