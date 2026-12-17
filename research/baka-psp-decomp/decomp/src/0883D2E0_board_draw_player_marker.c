typedef struct {s16 x,y;} Pos;
typedef struct {u8 pad[0x2b];u8 selected;u8 pad2[0x14];f32 scale;u8 pad3[0x64];u8 origin[1];} UI;
typedef struct {u8 pad[0x380];u8*resource;} Resources;
typedef struct {u8 pad[5];u8 id;u8 pad2[3];u8 frame;} Info;
extern u8 D_005200EA[],D_007000EA[];
extern UI board_scene_state;extern Resources sprite_resource_table;extern u8 board_player_table[];
extern Info*items_get_or_default(void*,s32);extern s32 board_player_has_any_flags(void*,s32);
extern Pos board_motion_get_draw_origin(void*);
extern void board_get_tile_pixel_position(u8,s16*,s16*),board_scale_position(s16*,s16*);
extern s32 board_point_in_padded_view(s16,s16,s32,s32);
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_centered_scaled_uv(s32,u32,u16,u16,s32,f32);
static inline u32 frame_key(Info*i){return i->frame*18+(u32)D_007000EA;}
s32 board_draw_player_marker(s32 arg0,s32 arg1){
u8 id=arg0,row=arg1;s16 x,y;Pos pos;s16 dx,dy; s32 ret;Info*info;s32 px,py;u32 image;f32 renderScale;s32 size;
info=items_get_or_default(board_player_table,id);ret=1;
if(!board_player_has_any_flags(info,1) || id==board_scene_state.selected)return 0;
pos=board_motion_get_draw_origin(board_scene_state.origin);
board_get_tile_pixel_position(items_get_or_default(board_player_table,id)->id,&x,&y);
x+=76;y=y+row*-20-10;board_scale_position(&x,&y);
if(!board_point_in_padded_view(x,y,128,128))return 0;
if(board_scene_state.scale==1.0f){
sprite_set_active_resource(56);texture_bind_with_offsets(sprite_resource_table.resource+12,1,1);
px=x-pos.x;py=y-pos.y;
}else{
sprite_set_active_resource(56);texture_bind_with_offsets(sprite_resource_table.resource+12,0,0);
px=x-pos.x;py=y-pos.y;
}
image=id*26;image+=(u32)D_005200EA;
sprite_draw_centered_scaled_uv(308,image,(u16)px,(u16)py,-1,board_scene_state.scale);
image=frame_key(items_get_or_default(board_player_table,id));
x+=(18.0f-board_scene_state.scale*18.0f)*0.5f;
y+=(18.0f-board_scene_state.scale*18.0f)*0.5f;
size=(s32)(board_scene_state.scale*4.0f);dx=size;dy=size;
board_scale_position(&dx,&dy);
renderScale=board_scene_state.scale;
sprite_draw_centered_scaled_uv(309,image,(u16)(x+dx-pos.x),(u16)(y+dy-pos.y),-1,renderScale);
return ret;
}
