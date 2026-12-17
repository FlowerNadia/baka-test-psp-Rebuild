/* identical to exam_state_construct (matched), with its names changed by decompdecomp */
extern void board_step_voice_reset(void *);
extern void gmo_object_reset(void *);
extern void text_block_reset(void *);
extern void card_use_reset(void *);
extern void card_draw_reset(void *);
extern void card_draw_init_id_list(void *);
void *board_step_voice_construct(void *p) { board_step_voice_reset(p); return p; }
void *gmo_object_construct(void *p) { *(s32 *)((u8 *)p+0x24)=0; gmo_object_reset(p); return p; }
void *card_use_prompt_construct(void *p) { text_block_reset((u8 *)p+0x14); card_use_reset(p); return p; }
void *card_info_construct(void *p) { text_block_reset((u8 *)p+0x2c); text_block_reset((u8 *)p+0x2c8); card_draw_reset(p); card_draw_init_id_list(p); *((u8 *)p+6)=255; return p; }