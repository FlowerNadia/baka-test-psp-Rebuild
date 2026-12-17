typedef struct {u8 pad[0x22];u8 mode;u8 pad2[0xf5];s16 x,y;u8 pad3[0x440];s16 dx,dy;} DrawState;
extern DrawState extras_menu_state;
extern s32 slot_get_selected_bank(s32);
extern void slot_draw_crossfade_at(u8,s32,s32,s32,s32);
extern void slot_draw_image_layer(s32,s32,s32,s16,s16);
extern void texture_draw_selected_group4(s32);
void extras_gallery_draw_viewer(void){if(0==extras_menu_state.mode){slot_draw_crossfade_at(1,0,0,0,0);}else if(1==extras_menu_state.mode){slot_draw_image_layer(1,(slot_get_selected_bank(1)^1)&255,255,extras_menu_state.x,extras_menu_state.y);slot_draw_image_layer(1,slot_get_selected_bank(1),255,(s16)(extras_menu_state.x+extras_menu_state.dx),(s16)(extras_menu_state.y+extras_menu_state.dy));}else{texture_draw_selected_group4(-1);}}