typedef struct {u8 p0[12];u8 kind;u8 pD[15];u16 a,b,c;u8 p22[10];u8 level,id,special;u8 rest[33];} Unit80;
typedef struct {u8 p[0x250];u8 *a;u8 p254[12];u8 *b;u8 p264[12];u8 *c;} ResourceTable;
extern Unit80 save_slot_cache[];
extern ResourceTable sprite_resource_table;
extern u16 save_detail_sprite_ids[];
extern u8 save_detail_numbers[],save_detail_variant_flags[];
extern struct {u8 pad[0x84c]; f32 value;} savedata_work;
extern void character_frame_state_step(u8),sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32);
extern s32 character_frame_packed_uv(u8),save_slot_weekday_index(s32);
extern void sprite_draw_id_at(u16,s32,s32,s32,s32);
extern void sprite_draw_tile_at(s32,s32,s32,s32,s32,s32),sprite_draw_id_uv_offset_at(s32,s32,s32,s32,s32,s32);
extern void ui_draw_decimal_at(u8,s32,s16,s16,u32,u8,u8),ui_draw_two_digits_at(u8,s32,s16,s16,u32,u8);
extern void save_menu_draw_playtime(s32,s32,s32,s32),save_menu_draw_rotating_effect(void);
void save_menu_draw_slot_details(u8 arg0,s32 arg1) {
    if(arg0<100) {
        u8 level=0;
        u8 kind=20;
        if(save_slot_cache[arg0].special==0)kind=save_slot_cache[arg0].kind-1;
        level=save_slot_cache[arg0].level;
        sprite_set_active_resource(38);
        texture_bind_with_offsets(sprite_resource_table.b+12,0,0);
        if(save_slot_cache[arg0].special!=0 || save_detail_variant_flags[kind]!=0)
            sprite_draw_id_uv_offset_at(109,level*0x300000+0x300000,114,62,65535,arg1);
        else sprite_draw_id_at(109,114,62,65535,arg1);
        sprite_set_active_resource(37);
        texture_bind_with_offsets(sprite_resource_table.a+12,0,0);
        ui_draw_decimal_at(14,save_slot_cache[arg0].a,176,50,arg1,3,4);
        sprite_draw_id_at(52,200,50,65535,arg1);
        ui_draw_two_digits_at(14,save_slot_cache[arg0].b,210,50,arg1,3);
        sprite_draw_id_at(53,222,50,65535,arg1);
        ui_draw_two_digits_at(14,save_slot_cache[arg0].c,232,50,arg1,3);
        sprite_draw_id_at(54,244,50,65535,arg1);
        sprite_draw_id_at(7,254,50,65535,arg1);
        sprite_draw_id_uv_offset_at(51,save_slot_weekday_index(arg0)*0xA0000,260,50,65535,arg1);
        save_menu_draw_playtime(arg0,108,36,arg1);
        if(save_slot_cache[arg0].special)sprite_draw_id_at(56,122,68,65535,arg1);
        else {
            sprite_draw_id_at(55,122,68,65535,arg1);
            sprite_draw_id_at(8,194,68,65535,arg1);
            sprite_draw_id_at(save_detail_sprite_ids[kind],208,68,65535,arg1);
            if(save_detail_numbers[kind]!=255)ui_draw_two_digits_at(14,save_detail_numbers[kind],246,68,arg1,0);
        }
        if(save_slot_cache[arg0].id==255) {
            savedata_work.value=0.0f;
            sprite_draw_id_at(32,382,40,65535,arg1);
        } else {
            save_menu_draw_rotating_effect();
            sprite_set_active_resource(39);
            texture_bind_with_offsets(sprite_resource_table.c+12,1,1);
            character_frame_state_step(save_slot_cache[arg0].id);
            sprite_draw_tile_at(110,character_frame_packed_uv(save_slot_cache[arg0].id),390,16,65535,arg1);
        }
    }
}
