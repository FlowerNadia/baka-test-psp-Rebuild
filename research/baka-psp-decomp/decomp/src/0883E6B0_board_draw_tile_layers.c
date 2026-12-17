typedef struct DrawState {char pad0[0x22];u8 flag; char pad23[0x1d];f32 scale;char pad44[0x64];char a8[0x6c];char b114[0x2c];} DrawState;
typedef struct ResState {char pad0[0x3b0];s32 r3b0;char pad3b4[0x12c];s32 r4e0;} ResState;
extern DrawState board_scene_state;extern ResState sprite_resource_table;extern u32 board_special_tile_sprites[];
extern void sprite_set_active_resource(s32),sprite_draw_centered_scale(u16,u16,u16,s32,s32,f32),sprite_draw_centered_scaled_uv(u16,s32,u16,u16,s32,f32),texture_bind_with_offsets(s32,s32,s32);
typedef union Point2 {s32 value;struct {s16 x,y;} c;} Point2;
extern Point2 board_motion_get_draw_origin(void*);extern s32 board_tile_count(s32),board_tile_id(u8);
extern void board_scale_position(s16*,s16*),board_get_tile_pixel_position(u8,s16*,s16*),board_draw_picker_effect(void*,s32),board_draw_property_variant(u16,s16,s16,s32),board_draw_tile_base(u16,s16,s16,s32);
extern s32 board_point_in_padded_view(s16,s16,s32,s32);
void board_draw_tile_layers(void){
s16 x,y; Point2 origin=board_motion_get_draw_origin(board_scene_state.a8);
s32 count=board_tile_count(origin.value);
s32 dx=(s16)(s32)(board_scene_state.scale*9.0f); s32 offy=(s16)(s32)(board_scene_state.scale*18.0f); s32 dy=(s16)(s32)(board_scene_state.scale*-12.0f);
s32 i; s32 color=-1;
for(i=0;i<count;i++){
board_get_tile_pixel_position((u8)i,&x,&y);board_scale_position(&x,&y);
if(board_point_in_padded_view(x,y,128,128))board_draw_tile_base((u16)i,(s16)(x-origin.c.x),(s16)(y-origin.c.y),color);
}
color=-1;
if(board_scene_state.flag)board_draw_picker_effect(board_scene_state.b114,-1);
for(i=0;i<count;i++){
board_get_tile_pixel_position((u8)i,&x,&y);board_scale_position(&x,&y);
if(board_point_in_padded_view(x,y,128,128)){
s32 id; s32 small;
{s32 ox,oy;x-=origin.c.x;y-=origin.c.y;ox=(s16)(s32)(board_scene_state.scale*28.0f);oy=(s16)(s32)(board_scene_state.scale*-28.0f);
board_draw_property_variant((u16)i,(s16)(x+ox),(s16)(y+oy),color);}
id=board_tile_id((u8)i);small=id<10;
if(small){u32 *entry=&board_special_tile_sprites[id];if(*entry<405){
s16 ox,oy; s16 ax,ay;
sprite_set_active_resource(78);texture_bind_with_offsets(sprite_resource_table.r4e0+12,0,0);
ox=(s16)(s32)((board_scene_state.scale*128.0f-128.0f)*0.5f);
oy=(s16)(s32)((board_scene_state.scale*64.0f-64.0f)*0.5f);
ax=x+ox;ay=y+oy;sprite_draw_centered_scale((u16)*entry,(u16)(ax+ox),(u16)(ay+oy+dy),65535,-1,board_scene_state.scale);
}}
if(!small){
s16 ox,oy; s32 tile;
if(board_scene_state.scale==1.0f){
sprite_set_active_resource(59);texture_bind_with_offsets(sprite_resource_table.r3b0+12,0,0);
}else{
sprite_set_active_resource(59);texture_bind_with_offsets(sprite_resource_table.r3b0+12,1,1);
}
id=(u16)(id-10);
tile=(id%2)*110;
tile+=(id/2)*0xe0000;
ox=(s16)(s32)((board_scene_state.scale*110.0f-110.0f)*0.5f);
oy=(s16)(s32)((board_scene_state.scale*14.0f-14.0f)*0.5f);
sprite_draw_centered_scaled_uv(6,tile,(u16)(x+dx+ox),(u16)(y+offy+oy),-1,board_scene_state.scale);
}
}
}
}
