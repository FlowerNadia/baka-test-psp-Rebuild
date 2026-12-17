/* identical to card_use_prompt_construct (matched), with its names changed by decompdecomp */
extern void exam_reset_state(void *);
extern void gmo_object_reset(void *);
extern void text_block_reset(void *);
extern void board_round_event_init(void *);
extern void card_draw_reset(void *);
extern void card_draw_init_id_list(void *);
void *exam_state_construct(void *p) { exam_reset_state(p); return p; }
void *gmo_object_construct(void *p) { *(s32 *)((u8 *)p+0x24)=0; gmo_object_reset(p); return p; }
void *board_scene_text_panel_construct(void *p) { text_block_reset((u8 *)p+0x14); board_round_event_init(p); return p; }
void *card_info_construct(void *p) { text_block_reset((u8 *)p+0x2c); text_block_reset((u8 *)p+0x2c8); card_draw_reset(p); card_draw_init_id_list(p); *((u8 *)p+6)=255; return p; }