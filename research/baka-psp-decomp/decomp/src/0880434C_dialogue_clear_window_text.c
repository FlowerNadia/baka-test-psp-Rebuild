typedef struct { s32 base; s32 cursor; u8 pad8[4]; u8 code; u8 padD[0x2FC-0xD]; u8 text[0xC8C-0x2FC]; s32 *offsets; s32 xC90; s32 xC94; s32 xC98; } State;
extern State dialogue_script_state;
extern void dialogue_clear_full_texture(s32);
extern void dialogue_reload_slot_sprites(void);
extern void slots_init_with_bank_base(s32,s32,s32,s32);
extern void dialogue_clear_label(s32);
extern void dialogue_flush_label(s32);
extern void label_rasterize_glyphs(s32,s32,void*);
s32 script_get_text_ptr(u16 a) { return dialogue_script_state.base+dialogue_script_state.offsets[a]; }
void dialogue_clear_window_text(u8 a) { dialogue_clear_full_texture(dialogue_script_state.xC98); dialogue_reload_slot_sprites(); if(a) slots_init_with_bank_base(1,0,dialogue_script_state.xC90,1); }
void msg_clear_speaker(u8 a) { dialogue_clear_label(0); dialogue_flush_label(0); if(a==0) label_rasterize_glyphs(0,3,dialogue_script_state.text); else if(a==1) dialogue_script_state.text[0]=0; }
void script_set_state_and_advance(u8 a,u8 b) { dialogue_script_state.code=a; dialogue_script_state.cursor+=b*2; }