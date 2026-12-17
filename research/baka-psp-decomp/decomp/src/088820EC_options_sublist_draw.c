typedef struct {u8 pad[0xce];s16 y;u8 pad2[8];s32 idx;} State;extern State options_scene_state;typedef struct {u8 pad[0xc0];u8 *p;} Assets;extern Assets sprite_resource_table;extern s32 options_voice_label_uv[];extern s16 options_voice_label_widths[];
extern void options_make_alpha_colors(u16,s32*,s32*),render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_set_pos_color(s32,s16,s32,s32),sprite_set_packed_uv(s32),sprite_set_tile_size(u16,s32),sprite_draw_prepared_tile(void);
void options_sublist_draw(u16 arg0){s32 a,b; s32 idx,row,j,selected;s32 y; s32 val;
if(arg0){idx=options_scene_state.idx;if(idx-3<0)idx=(idx+8)&65535;else idx=(idx-3)&65535;
options_make_alpha_colors(arg0,&a,&b);render_set_vertex_depth(7);sprite_set_active_resource(12);texture_bind_with_offsets(sprite_resource_table.p+12,0,0);
y=(options_scene_state.y+44)&65535;
row=0;do {j=0;do {if(idx>=11)idx=0;val=options_voice_label_uv[idx]+(row==3?0x100000:0);sprite_set_pos_color(198,(s16)y,65535,a);sprite_set_packed_uv(val);sprite_set_tile_size(options_voice_label_widths[idx]&65535,16);sprite_draw_prepared_tile();j++;idx=(idx+1)&65535;}while(j<1);y=(y+28)&65535;row++;}while(row<7);}
}