extern s32 cri_utf_get_u8();
extern s32 cri_utf_get_u16();
s32 cri_utf_get_s8(void){return (s8)cri_utf_get_u8();}
s32 cri_utf_get_s16(void){return (s16)cri_utf_get_u16();}
typedef struct {s32 kind; s32 name; u8 pad8; u8 active; u16 offset; s32 padc; s32 v[6];} Entry;
typedef struct {u8 pad[0x24];u8 *data;u32 pad28;u16 count,stride;u32 frames;Entry *entries;} Obj;
extern void cri_utf_decode_value(Obj*,void*,s32);
extern s32 libc_compare_cstrings(s32,s32);
s32 cri_utf_get_value(Obj *o,u32 frame,s32 idx,s32 *out){
 Entry *e=o->entries+idx;
 u32 f=frame; frame=(u32)out;
 if(e->active && f<o->frames) cri_utf_decode_value(o,o->data+o->stride*f+e->offset,e->kind);
 else {((s32*)frame)[0]=e->v[0];out[1]=e->v[1];out[2]=e->v[2];out[3]=e->v[3];out[4]=e->v[4];out[5]=e->v[5];}
 return 1;
}
s32 cri_utf_find_column(Obj *o,s32 name){
 s32 i=0, off; u16 n=o->count;
 if(n) {off=0; do {s32 r=libc_compare_cstrings(name,*(s32*)(off+(u32)o->entries+4));off+=40;if(!r) break;i++;n=o->count;}while(i<(n&0xffff));}
 return i!=(o->count&0xffff)?i:-1;
}