typedef struct {u8 pad[0x2C];u16 number;u8 gap[0xEE];s32 value;u8 gap2[0x28];u8 flagA,flagB;u8 gap3[8];u8 flagC,flagD;} Panel;
typedef struct {u8 pad[0x154];Panel panel;} PanelState;
typedef struct {u8 pad[0x170];u8 *font;u8 gap[0x4C];u8 *sprite;} Assets;
extern Assets sprite_resource_table;
extern PanelState extras_menu_state;
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_id_at(u16,s32,s32,s32,s32);
extern void sprite_draw_id_uv_offset_at(s32,s32,s32,s32,s32,s32),sprite_draw_x_advance_at(s32,s32,s32,s32,s32,s32),sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);
extern void extras_draw_track_number(s32,s32,s32,s32,s32,s32),extras_draw_scrolling_track_title(s32,s32,s32,s32);
void extras_draw_track_status(s32 color){
 Panel *p=&extras_menu_state.panel;
 s32 id,id2,id3;
 sprite_set_active_resource(28);
 texture_bind_with_offsets(sprite_resource_table.sprite+12,0,0);
 sprite_draw_id_at(0x70,4,0xF8,0xFFFF,color);
 sprite_draw_id_at(0x77,10,0xEC,0xFFFF,color);
 sprite_draw_id_at(0x78,0x24,0xEC,0xFFFF,color);
 sprite_draw_id_at(0x79,0x3E,0xEC,0xFFFF,color);
 id=0x72;if(p->flagD)id=0x71;
 sprite_draw_id_at((u16)id,10,0xFC,0xFFFF,color);
 if(p->flagA && !p->flagD && !p->flagC)id2=0x22;
 else if(p->flagB && !p->flagD && !p->flagC)id2=0x24;
 else {if(p->number<10)id2=0x25;else id2=0x23;}
 sprite_draw_id_at((u16)id2,0x24,0xFC,0xFFFF,color);
 id3=0x74;if(p->flagC)id3=0x73;
 sprite_draw_id_at((u16)id3,0x34,0xFC,0xFFFF,color);
 sprite_draw_x_advance_at(0x6E,0x140,0x50,0xEC,0xFFFF,color);
 sprite_draw_horizontal_strip_at(0x6B,0x50,0xEC,0x11C,0xFFFF,color);
 if(p->number<10){
 sprite_draw_id_uv_offset_at(0x6F,p->value*16,0x58,0xF2,0xFFFF,color);
 sprite_draw_id_at(0x60,0x6C,0xF2,0xFFFF,color);
 extras_draw_track_number(0x65,1,p->number&255,0x58,0xEE,color);
 sprite_set_active_resource(23);
 texture_bind_with_offsets(sprite_resource_table.font+12,0,0);
 extras_draw_scrolling_track_title(10,0xA3,0xF1,color);
 }
}