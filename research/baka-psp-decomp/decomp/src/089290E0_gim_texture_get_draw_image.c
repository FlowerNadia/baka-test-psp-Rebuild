typedef struct{ s32 pad[3];s32 a,b;void*owned;s32*extra;}Obj6;
s32 gim_texture_get_draw_image(Obj6*p){s32 r=0;if(p){if(p->extra)r=p->extra[0];else r=p->a;}return r;}
s32 gim_texture_get_draw_palette(Obj6*p){s32 r=0;if(p){if(p->extra)r=p->extra[1];else r=p->b;}return r;}
extern void gim_free_resource(void*);extern void gim_free_cache(void*);
void gim_texture_discard_draw_data(Obj6*p,s32 flags){s32 f=flags;if(p){if(flags&2){s32*t=p->extra;f=t?flags|1:f;gim_free_cache(t);p->extra=0;}if(f&1){gim_free_resource(p->owned);p->owned=0;}}}
extern u32 D_08957120[];
s32 gim_emit_fallback_texture(void*unused,u32**cursor,u32 end){s32 bits=31-__builtin_allegrex_clz(1);u32 addr=(u32)D_08957120;u32*p=*cursor;u32 next=(u32)(p+6);u32 cmd1=(addr&0xFFFFFF)|0xA0000000,cmd2=(((addr>>24)&15)<<16)|0xA8000008,cmd3=(bits<<8)|0xB8000000|bits;s32 r=0;if(end>=next){p[5]=0xCB000000;r=1;*cursor=(u32*)next;p[0]=0xC2000000;p[1]=0xC3000000;p[2]=cmd1;p[3]=cmd2;p[4]=cmd3;}return r;}