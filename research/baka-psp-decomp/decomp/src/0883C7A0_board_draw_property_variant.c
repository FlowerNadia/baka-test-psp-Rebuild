typedef struct{u8 pad[0x390];u8 *sheet39;u8 gap[12];u8 *sheet3A;} Sheets;
typedef struct{u8 pad[0x40];f32 scale;} RenderState;
extern Sheets sprite_resource_table;extern RenderState board_scene_state;
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32);
extern s32 board_tile_id(s32),board_tile_level(s32,s32);
extern void sprite_draw_centered_scaled_uv(s32,s32,s32,s32,s32,f32);
void board_draw_property_variant(u16 arg0,s16 x,s16 y,s32 color){
s32 id=arg0&255; s32 type,index;s16 dx,dy;
type=board_tile_id(id);
if(type>=10&&type<62){
index=(u8)(type-10)*5;index=(index+board_tile_level(id,0)-1)&255;
if(index>=30){sprite_set_active_resource(58);texture_bind_with_offsets(sprite_resource_table.sheet3A+12,1,1);index=(u8)(index-30);

}else{sprite_set_active_resource(57);texture_bind_with_offsets(sprite_resource_table.sheet39+12,1,1);
}
dx=(s16)(s32)((board_scene_state.scale*72.0f-72.0f)*0.5f);
dy=(s16)(s32)((board_scene_state.scale*58.0f-58.0f)*0.5f);
sprite_draw_centered_scaled_uv(2,(index%6)*74+(index/6)*0x3c0000,(x+dx)&65535,(y+dy)&65535,color,board_scene_state.scale);
}}