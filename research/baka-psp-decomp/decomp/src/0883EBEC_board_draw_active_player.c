typedef struct {s16 x,y;} Pos8;
typedef struct {u32 w0;u8 b4,id,b6,state;u32 w8,wC,w10;f32 x,y;u8 action;u8 pad1d[3];u32 w20;s16 alpha;u16 pad26;} Info8;
typedef struct {u8 pad0[0x31];u8 locked;u8 pad32[14];f32 scale;u8 count,selected,excluded;u8 pad47[0x61];Pos8 origin;} UI8;
typedef struct {u8 pad[0x370];u8 *normal;u8 pad374[12];u8 *selected;} Resources8;
typedef struct {u8 pad[0x14];s32(*poll)(s32);} Input8;
extern UI8 board_scene_state;extern Resources8 sprite_resource_table;extern Input8 pad_api;extern u8 board_player_table[],D_00FFFFFF[],D_004200EA[];
extern Info8*items_get_or_default(void*,s32);extern Pos8 board_motion_get_draw_origin(void*);
extern s32 board_tile_pixel_x(u8),board_tile_pixel_y(u8);
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),board_draw_route_arrows(s32,s16,s16,u32),board_scale_position(s16*,s16*),blc_build_character_frame(s32,u8,s32);
extern void sprite_draw_centered_scale(s32,s32,s32,s32,u32,f32),blc_entry_draw_scaled_at(s32,s16,s16,s32,u32,s32,s32,f32),sprite_draw_centered_scaled_uv(s32,s32,s32,s32,u32,f32),sprite_draw_id_at(s32,s16,s16,s32,u32);
void board_draw_active_player(s32 arg){
s32 id=arg&255;Info8 info=*items_get_or_default(board_player_table,id);s32 flag=0;Pos8 p,origin;s32 i,j;s16 dx,dy;
origin=board_motion_get_draw_origin((u8*)&board_scene_state+0xa8);
p.x=board_tile_pixel_x(info.id);p.y=board_tile_pixel_y(info.id);
sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.normal+12,1,1);
board_draw_route_arrows(id,(s16)(p.x-origin.x),(s16)(p.y-origin.y),((u32)info.alpha<<24)|(u32)D_00FFFFFF);
p.x=(s16)(s32)info.x;p.y=(s16)(s32)info.y;
for(i=0;i<board_scene_state.count;i++){if(i!=board_scene_state.excluded && items_get_or_default(board_player_table,i)->id==info.id){p.x-=4;break;}}
board_scale_position(&p.x,&p.y);
dx=(s32)(board_scene_state.scale*52.f);dy=(s32)(board_scene_state.scale*118.f);
sprite_draw_centered_scale(77,(u16)(p.x-origin.x+dx),(u16)(p.y-origin.y+dy),65535,((u32)info.alpha<<24)|(u32)D_00FFFFFF,board_scene_state.scale);
if(board_scene_state.locked==0){
if(pad_api.poll(0)&512){for(j=0;j<2;j++)blc_build_character_frame(id,info.action,1);}
else blc_build_character_frame(id,info.action,1);
}
if(info.state==0||info.state==1)flag=1;
blc_entry_draw_scaled_at(id,(s16)(p.x-origin.x),(s16)(p.y-origin.y),65535,((u32)info.alpha<<24)|(u32)D_00FFFFFF,flag,0,board_scene_state.scale);
if(id==board_scene_state.selected){
sprite_set_active_resource(56);texture_bind_with_offsets(sprite_resource_table.selected+12,1,1);
dx=(s32)(board_scene_state.scale*38.f);dy=(s32)(board_scene_state.scale*36.f);
sprite_draw_centered_scaled_uv(78,id*48+(s32)D_004200EA,(u16)(p.x-origin.x+dx),(u16)(p.y-origin.y+dy),((u32)info.alpha<<24)|(u32)D_00FFFFFF,board_scene_state.scale);
sprite_set_active_resource(55);texture_bind_with_offsets(sprite_resource_table.normal+12,1,1);
dx=(s32)(board_scene_state.scale*42.f);dy=(s32)(board_scene_state.scale*38.f);
sprite_draw_id_at(15,(s16)(p.x-origin.x+dx),(s16)(p.y-origin.y+dy),65535,((u32)info.alpha<<24)|(u32)D_00FFFFFF);
}
}