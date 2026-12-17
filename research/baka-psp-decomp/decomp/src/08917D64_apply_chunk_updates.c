typedef struct Chunk { s16 type; u16 offset; u32 size; u32 child; } Chunk;
typedef struct Obj { Chunk *root; u8 pad[24]; u32 *buffer; } Obj;
extern void *emit_ge_prim(void *, u32);
extern void gu_patch_jump_to_current_list(void *);
extern Chunk *gmo_part_get_vertex_array_chunk(void *, s32);
extern void gmo_draw_repeated_primitives(void *, void *);
extern void gmo_draw_spline_patch(void *, void *);
extern void gmo_draw_bezier_patch(void *, void *);
extern void gmo_draw_grid_strips(void *, void *);
void apply_chunk_updates(Obj *obj, void *table) {
 void *handle; Chunk *p; u8 *end; void *dest; s32 last;
 if (__builtin_expect(obj->buffer != 0,1)) handle=emit_ge_prim(obj->buffer+1,obj->buffer[0]); else handle=0;
 dest=0; last=-1;
 p=obj->root; end=(u8*)p+p->size;
 p=(Chunk*)((u8*)p+(p->type<0?p->size:p->child));
 for (;(u8*)p<end;p=(Chunk*)((u8*)p+p->size)) {
  s32 type=(u16)p->type & 0x7fff;
  if ((u32)(type-102)>=5) continue;
  {
   u8 *data=(u8*)p+(p->type<0?8:p->offset);
   s32 id=*(s32*)data;
   if (last!=id) {
    Chunk *found=gmo_part_get_vertex_array_chunk(table,id);
    if (!found) continue;
    { u8 *payload=(u8*)found+8;
    if(found->type>=0) payload=(u8*)found+found->offset;
    dest=payload; }
    last=id;
   }
   switch(type) {
    case 102:gmo_draw_repeated_primitives(dest,data);break;
    case 104:gmo_draw_spline_patch(dest,data);break;
    case 105:gmo_draw_grid_strips(dest,data);break;
    case 106:gmo_draw_bezier_patch(dest,data);break;
   }
  }
 }
 if(handle)gu_patch_jump_to_current_list(handle);
}
