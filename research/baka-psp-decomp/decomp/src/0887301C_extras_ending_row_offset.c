/* identical to extras_gallery_row_offset (matched), with its names changed by decompdecomp */
extern u8 extras_menu_state[],D_0895B640[];
extern u16 extras_gallery_unlocked_images[20][12];
void input_map_init(void*); void runtime_register_exit_node(void*);
u16 extras_ending_row_offset(u8 a,u8 b) {return b+a;}
u16 extras_gallery_row_index(u8 a,u8 b) { s32 t=extras_menu_state[0x28]*5; return t+extras_ending_row_offset(a,b); }
u16 extras_gallery_get_image_id(u8 a,u8 b,u8 c) {return extras_gallery_unlocked_images[a*20+b][c];}
void extras_init_input_bindings(void) {input_map_init(extras_menu_state+0x56C);runtime_register_exit_node(D_0895B640);}
