typedef struct {s16 x,y;} Pair3;
typedef struct {u8 pad0;u8 active;u8 pad2[2];u8 count;u8 pad5[3];s16 pos,neg;u8 padC[4];Pair3 points[8];} State3;
typedef struct {u8 pad[0x4a0];u8 *obj;} Globals3;
typedef struct {u8 pad[12];f32 (*value)(u8);} Tween3;
extern State3 board_group_gain_overlay_state;
extern Globals3 sprite_resource_table;
extern Tween3 D_0893C00C;
extern u8 D_007401B8;
extern Pair3 board_camera_get_draw_origin(void);
extern s32 render_get_vertex_depth(void);
extern void group7_anim_draw(s32,s16,s16,s32,s32);
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_resized_uv_at(s32,u32,s32,s32,s16,s32,s32);
extern void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);
extern void sprite_draw_id_at(s32,s16,s32,s32,s32);
void board_group_gain_overlay_draw(void){
 Pair3 p; s32 offset=0; s32 i; s32 color; State3 *st;
 p=board_camera_get_draw_origin();
 if(board_group_gain_overlay_state.active){
 i=0;
 if(i<board_group_gain_overlay_state.count){
 do {
 s16 x=board_group_gain_overlay_state.points[i].x+166;
 s16 y=board_group_gain_overlay_state.points[i].y-86;
 x-=p.x;y-=p.y;
 s32 image=render_get_vertex_depth();
 group7_anim_draw(0,x,y,image,-1);
 i++;
 }while(i<board_group_gain_overlay_state.count);
 }
 if(board_group_gain_overlay_state.pos)offset=(s16)(s32)(D_0893C00C.value((u8)board_group_gain_overlay_state.pos)*480.0f);
 else if(board_group_gain_overlay_state.neg)offset=(s16)-(s32)(D_0893C00C.value((u8)board_group_gain_overlay_state.neg)*480.0f);
 sprite_set_active_resource(74);
 texture_bind_with_offsets(sprite_resource_table.obj+12,1,1);
 color=-1;
 sprite_draw_resized_uv_at(275,(u32)&D_007401B8,480,42,(s16)offset,114,color);
 sprite_draw_horizontal_strip_at(321,(offset+92)&65535,116,220,65535,color);
 sprite_draw_id_at(284,(s16)(offset+142),124,65535,color);
 }
}