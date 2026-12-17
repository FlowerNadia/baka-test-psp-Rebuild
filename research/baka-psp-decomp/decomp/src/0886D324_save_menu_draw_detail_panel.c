typedef struct{u8 pad[0x250];u8 *ptr;} GD324;extern GD324 sprite_resource_table;typedef struct{u8 pad[0x864];u8 flag;} SD324;extern SD324 savedata_work;
void sprite_set_active_resource(s32);void sprite_draw_id_at(s32,s32,s32,s32,s32);void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);void ui_draw_three_digits_at(s32,s32,s32,s32,s32,s32);void texture_bind_with_offsets(void*,s32,s32);
s32 save_slot_is_displayable(s32);void save_menu_draw_detail_labels(s32,s32,s32);void save_menu_draw_nine_slice(s32,s32,s32,s32,s32,s32);void save_menu_draw_empty_details(s32);void save_menu_draw_slot_details(s32,s32);
void save_menu_draw_detail_panel(u8 id,s32 arg){
s32 enabled,x;
if(id<100){enabled=save_slot_is_displayable(id)!=0;
sprite_set_active_resource(37);texture_bind_with_offsets(sprite_resource_table.ptr+12,0,0);
x=73;if(!savedata_work.flag)x=64;
save_menu_draw_nine_slice(x,108,36,348,72,arg);
x=39;if(!savedata_work.flag)x=36;
sprite_draw_horizontal_strip_at(x&65535,110,38,34,65535,arg);
sprite_draw_id_at(0,114,42,65535,arg);
ui_draw_three_digits_at(3,id+1,130,42,arg,3);
save_menu_draw_detail_labels(108,36,arg);
if(enabled)save_menu_draw_slot_details(id,arg);else save_menu_draw_empty_details(arg);
}}