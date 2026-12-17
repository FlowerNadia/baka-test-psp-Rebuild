typedef struct {u8 b[8];} State541;extern u8 D_003C00C8[],D_00FFFFFF[];
extern State541 board_random_direction_state;
typedef struct {u8 b[8];} Entry541;extern u8 board_player_table[];
typedef struct {s16 x,y;} XY541;
extern Entry541 *board_get_turn_info(void);
extern Entry541 *items_get_or_default(void*,u8);
extern XY541 board_camera_get_draw_origin(void);
extern s32 board_tile_pixel_x(u8),board_tile_pixel_y(u8);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_tile_at(s32,u32,s16,s16,u16,s32);
extern void sprite_draw_centered_scaled_uv(s32,u32,u16,u16,u32,f32);
typedef struct {u8 pad[0x370];u8 *p;} G541;extern G541 sprite_resource_table;
typedef struct {void *p[3];f32(*value)(u8);f32(*alpha)(u8);} VT541;extern VT541 D_0893C00C;
void board_random_direction_draw(void){
XY541 pos;s16 x,y;u8 idx,orient;u32 image;f32 v,a,scale;u32 color;
if(board_random_direction_state.b[1]){
idx=board_get_turn_info()->b[2];
orient=items_get_or_default(board_player_table,idx)->b[7];
pos=board_camera_get_draw_origin();
x=board_tile_pixel_x(items_get_or_default(board_player_table,idx)->b[5])-pos.x;
y=board_tile_pixel_y(items_get_or_default(board_player_table,idx)->b[5])-pos.y;
switch(orient){case 0:x+=99;break;case 1:x+=99;y+=51;break;case 2:y+=51;break;case 3:y+=0;break;}
image=orient*0x120000+(u32)D_003C00C8;
sprite_set_active_resource(55);
texture_bind_with_offsets(sprite_resource_table.p+12,0,0);
sprite_draw_tile_at(0x105,image,x,y,65535,-1);
if(board_random_direction_state.b[6]>0){
v=D_0893C00C.value(board_random_direction_state.b[6]);
a=D_0893C00C.alpha(board_random_direction_state.b[6]);
color=(((s16)(s32)(a*255.0f)>>1)<<24)|(u32)D_00FFFFFF;
scale=v*0.5f+1.0f;
sprite_draw_centered_scaled_uv(0x105,image,x&65535,y&65535,color,scale);
}
}
}
