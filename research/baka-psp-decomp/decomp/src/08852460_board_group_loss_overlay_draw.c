typedef struct {s16 x,y;} P52460;
typedef struct {u8 p0,active,p2,p3,count,p5,p6,p7;s16 right,left;u8 pad[4];P52460 points[8];} S52460;
extern S52460 board_group_loss_overlay_state;
extern u8 D_007401B8[];
typedef struct {u8 p[0x4a0];u8 *object;} G52460; extern G52460 sprite_resource_table;
typedef struct {void *p[3]; f32 (*fn)(u8);} F52460;extern F52460 D_0893C00C;
P52460 board_camera_get_draw_origin(void);s32 render_get_vertex_depth(void);
void group7_anim_draw(s32,s16,s16,s32,s32);
void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);
void sprite_draw_resized_uv_at(s32,void*,s32,s32,s16,s32,s32);
void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);
void sprite_draw_id_at(s32,s16,s32,s32,s32);
void board_group_loss_overlay_draw(void){P52460 origin; s32 x,i,color; s16 px,py;
if(board_group_loss_overlay_state.active){
x=0;
origin=board_camera_get_draw_origin();
for(i=0;i<board_group_loss_overlay_state.count;i++){
px=board_group_loss_overlay_state.points[i].x+166;
py=board_group_loss_overlay_state.points[i].y-86;
px-=origin.x;
py-=origin.y;
group7_anim_draw(0,px,py,render_get_vertex_depth(),-1);
}
if(board_group_loss_overlay_state.right)x=(s16)(s32)(D_0893C00C.fn((u8)board_group_loss_overlay_state.right)*480.0f);
else if(board_group_loss_overlay_state.left)x=(s16)-(s32)(D_0893C00C.fn((u8)board_group_loss_overlay_state.left)*480.0f);
sprite_set_active_resource(74);
texture_bind_with_offsets(sprite_resource_table.object+12,1,1);
color=-1;
sprite_draw_resized_uv_at(0x113,D_007401B8,480,42,(s16)x,114,color);
sprite_draw_horizontal_strip_at(0x141,(x+92)&0xffff,116,220,0xffff,color);
sprite_draw_id_at(0x11b,(s16)(x+132),124,0xffff,color);
}}