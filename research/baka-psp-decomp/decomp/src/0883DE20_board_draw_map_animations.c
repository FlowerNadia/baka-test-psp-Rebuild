typedef struct {s16 x,y;} Point;
typedef struct {u8 pad[0x40];f32 scale;u8 gap[0x18];void *objects[19];Point pos;} DrawState;
typedef struct {u8 pad[0xDA0];u16 id;} DrawSelection;
typedef struct {u8 pad[0x630];u8 *resource;} DrawAssets;
extern DrawState board_scene_state;
extern DrawSelection scenario_session;
extern DrawAssets sprite_resource_table;
extern Point board_motion_get_draw_origin(void*),board_map_object_position(u8,u8);
extern s32 board_map_object_count(u8),board_map_anim_width(void*),board_map_anim_height(void*),board_point_in_padded_view(s16,s16,u16,u16);
extern void sprite_set_active_resource(s32),texture_bind_direct(void*,s32,s32),board_map_anim_draw(void*,s16,s16,s32,f32);
void board_draw_map_animations(void){
 Point base=board_motion_get_draw_origin(&board_scene_state.pos);
 s32 count=board_map_object_count((u8)scenario_session.id);
 s32 i;
 sprite_set_active_resource(0x63);
 texture_bind_direct(sprite_resource_table.resource+12,1,1);
 for(i=0;i<count;i++){
 if(board_scene_state.objects[i]){
 Point pos=board_map_object_position((u8)scenario_session.id,(u8)i);
 f32 t=1.0f-board_scene_state.scale;
 s16 dx=(s16)(s32)-(pos.x*t);
 s16 dy=(s16)(s32)-(pos.y*t);
 s16 x=pos.x+dx;
 s16 y=pos.y+dy;
 s32 w=board_map_anim_width(board_scene_state.objects[i]);
 s32 h=board_map_anim_height(board_scene_state.objects[i]);
 if(board_point_in_padded_view(x,y,(u16)(w*board_scene_state.scale),(u16)(h*board_scene_state.scale))){
 board_map_anim_draw(board_scene_state.objects[i],(s16)(x-base.x),(s16)(y-base.y),-1,board_scene_state.scale);
 }
 }
 }
}