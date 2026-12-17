typedef struct {s32 kind; s32 name; u8 pad8; u8 active; u16 offset; s32 padc; s32 v[6];} Entry;
typedef struct {u8 pad[0x24];u8 *data;u32 pad28;u16 count,stride;u32 frames;Entry *entries;} Obj;
extern void cri_utf_decode_value(Obj*,void*,s32,s32*);
s32 cri_utf_get_value(Obj *o,u32 frame,s32 idx,s32 *out){Entry *e=o->entries+idx;if(e->active && frame<o->frames) cri_utf_decode_value(o,o->data+o->stride*frame+e->offset,e->kind,out);else {__builtin_memcpy(out,e->v,24);}return 1;}