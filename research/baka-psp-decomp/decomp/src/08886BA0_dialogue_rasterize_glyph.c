extern void text_capture_append_glyph(s32);extern void text_wrap_grid_cursor(u8,u8);
typedef struct { u8 b[12]; s16 x; u8 pad[2]; u8 mode; u8 tail[7]; } State; extern State text_grid_state;extern s32 font18_bitmap_base;
extern void (*font_dispatch[])(s32,s32,s32,s32,s32);
s32 dialogue_rasterize_glyph(u16 a,s32 b,u8 c,u8 d) {s32 one=1;
if(text_grid_state.mode==1) text_capture_append_glyph(a);
font_dispatch[1](a,font18_bitmap_base,text_grid_state.b[0]*9+((s32)(text_grid_state.b[1]*0x2400)>>1)+b,d,512);
text_grid_state.b[0]++;
text_wrap_grid_cursor(text_grid_state.b[2],text_grid_state.b[3]);
text_grid_state.x+=c;return one;}