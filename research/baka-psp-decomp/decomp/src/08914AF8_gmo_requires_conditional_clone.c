typedef struct NodeAB { u8 pad[0x10]; s32 handle; u8 pad14[0x10]; s32 count; } NodeAB;
typedef struct ColAB { u8 pad[0x24]; NodeAB **a24, **a28; u8 pad2c[0xC]; s32 n38,n3c; u8 pad40[0x18]; u32 flags; } ColAB;
s32 gim_texture_is_animated(s32);
s32 gmo_get_mesh_filter_bit(ColAB*p){ s32 i; if(p) { for(i=0;i<16;i++) if(p->flags & (0x10000<<i)) return i; } return 0; }
typedef union {u32 word;struct{u32 lo:16;u32 hi:16;} bits;} BitsA;
void gmo_select_mesh_filter_bit(ColAB*p,s32 n){ BitsA v; v.word=0x10000U<<n; v.bits.lo=0; if(p) p->flags=(p->flags&0xffff)|v.word; }
u16 gmo_get_mesh_filter_mask(ColAB*p){ u16 r=0; if(p) r=*(u16*)&p->flags; return r; }
s32 gmo_requires_conditional_clone(ColAB*p){ s32 i,r=0; if(p){ for(i=0;i<p->n3c;i++){NodeAB*q=p->a28[i];if(q && q->count>0){r=1;goto done;}} for(i=0;i<p->n38;i++){NodeAB*q=p->a24[i];if(q && (gim_texture_is_animated(q->handle)&255)){r=1;goto done;}}r=0;}done:return r;}