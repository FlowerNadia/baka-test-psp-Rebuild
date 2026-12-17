typedef struct Obj { void *data; s32 f4; u32 flags; s32 fc; s32 f10; void *f14; s32 f18; void *f1c; u32 f20,f24; s32 f28,f2c; float f30,f34; } Obj;
typedef struct Chunk { s16 tag; u16 offset; u32 size; u32 child; } Chunk;
extern void gmo_mesh_clear_contents(Obj *);
extern void gmo_mesh_set_filter_mask(Obj *, u32, u32);
s32 gmo_mesh_load_chunks(Obj *o, Chunk *c) {
 u8 *end,*p,*d; u32 bit,v,clear; s32 tag; register s32 a,b,e,f,g,h,one;
 if(!o) return 0;
 if(!c) return 0;
 gmo_mesh_clear_contents(o);
 end=(u8*)c+c->size; o->data=c; p=end;
 if(c->tag>=0) p=(u8*)c+c->child;
 for(c=(Chunk*)p;(u8*)c<end;c=(Chunk*)((u8*)c+c->size)) {
 a=99; b=97; e=22; f=108; g=107; h=129; one=1;
 d=(u8*)c+8; if(c->tag>=0) d=(u8*)c+c->offset;
 tag=c->tag&0x7fff;

 if(tag==a) { o->f30=*(float*)d; o->flags|=1; o->f34=*(float*)(d+4); }
 else if(tag<100) {
   if(tag==b) o->f10=*(s32*)d;
   else if(tag<98) { if(tag==e) { if(!(*(u32*)d&7)) o->f1c=d; } }
   else { o->f14=d+4; o->f18=*(s32*)d; }
 } else if(tag==f) {
 v=0x10000U<<*(u32*)(d+4); gmo_mesh_set_filter_mask(o,0xffff0000U,(v|(v-1))&-(0x10000U<<*(u32*)d));
 } else if(tag<109) {
 if(tag==g) gmo_mesh_set_filter_mask(o,65535,*(u32*)d);
 } else if(tag==h) {
 bit=(u32)one<<*(u32*)d; clear=o->f24&~bit; o->f24=clear; o->f20|=bit; o->f24=*(u32*)(d+4)?clear|bit:clear;
 }
 } return 1;
}