typedef struct {s32 value;u16 count,zero;} StateBAB8;
extern StateBAB8 ui_counter_step_state;
typedef struct {char *base;s32 stride,pad;char *alternate;u32 split;s32 pad2;u32 pair[2];} EntryBA20;
extern EntryBA20 ui_digit_styles[];
extern void ui_tile_wipe_step(s32,s32,s32,void*,s32,s32,s32);
extern void draw_textured_tile(void*,void*,s32,s32);
void ui_counter_configure(s32 a,s32 b){b&=0xffff;ui_counter_step_state.value=a;ui_counter_step_state.count=b;ui_counter_step_state.zero=0;}
void ui_digit_style_wipe_step(s32 id,s32 x,s32 y,s32 flags,s32 p,s32 q){
 u32 off=(id&0xffff)*32; u32 flag=flags&0xffff;
 ui_tile_wipe_step((s16)x,(s16)y,*(s32*)((char*)ui_digit_styles+off),(char*)ui_digit_styles+24+off,flag,p&255,q&255);
}
s32 ui_digit_tile_uv(s32 id,u32 index) {
 EntryBA20 *p=(EntryBA20*)(((id&255)<<5)+(u32)ui_digit_styles);
 char *alternate=p->alternate;u32 split=p->split;s32 stride=p->stride;
 if(alternate || split) {if(index>=split)return (s32)(alternate+(index-split)*stride);return (s32)(p->base+index*stride);}
 return p->base+index*stride;
}
void ui_digit_draw_tile(s32 id,u32 index,s32 *out){
 s32 slot=id&255;EntryBA20 *p=&ui_digit_styles[slot];
 if(slot<64 && index<13){*out=ui_digit_tile_uv(slot,index);draw_textured_tile(out,p->pair,0,0);}
}