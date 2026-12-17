typedef struct {u8 pad[0xca8];s32 handle;} GlobalA;
typedef struct {u8 pad[0x90];u8 params[12];s32 value;u8 pad2[0x20];u8 params2[1];} GlobalB;
extern GlobalA dialogue_script_state;extern GlobalB D_08957788;
#define AT(t,b,o) (*(t *)((s32)&b+(o)))
extern void dialogue_writeback_texture_range(s32,s32,s32);
extern void memset(s32,s32,s32);
extern s32 dialogue_clear_and_render_label(void*,u8,void*,void*);
extern s32 label_rasterize_seven(void*,s32,u8,void*);
extern void dialogue_flush_label7(void);
void dialogue_flush_label(s32 a){s32 i=a&255;dialogue_writeback_texture_range(AT(s32,dialogue_script_state,i*28+0x310),0x1200,i);}
void dialogue_clear_label(s32 a){s32 i=a&255;memset(AT(s32,dialogue_script_state,i*28+0x310),0,0x1200);dialogue_flush_label(i);}
s32 dialogue_render_label_slot(void*a,s32 b,s32 c){s32 i=c&255; s32 off=i*28; s32 r;D_08957788.value=AT(s32,dialogue_script_state,off+0x308);r=dialogue_clear_and_render_label(a,b&255,(void*)(off+((s32)&dialogue_script_state+0x2fc)),(void*)((s32)&D_08957788+0x90));dialogue_flush_label(i);return r;}
s32 dialogue_render_label7(void*a,s32 b){s32 r=label_rasterize_seven(a,dialogue_script_state.handle,b&255,(void*)((s32)&D_08957788+0xc0));dialogue_flush_label7();return r;}