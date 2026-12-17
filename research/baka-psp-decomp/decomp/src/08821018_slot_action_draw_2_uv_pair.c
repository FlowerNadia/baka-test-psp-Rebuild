extern void slot_action_build_quad();
extern void quad_offset_packed(s32,s32);
extern void render_draw_2d_triangle_strip(void*,s32);
extern s16 D_08935288[];
extern u8 D_08958820[];
void slot_action_draw_2_uv_pair(u16 *a,u8*b,s16 x,s16 y,s32 z){
slot_action_build_quad(2,0,x,y,z);
slot_action_build_quad(2,1,(s16)(D_08935288[10]-D_08935288[8]+a[4]+x),(s16)(y+(D_08935288[11]-D_08935288[9])),z);
quad_offset_packed(0,b[2]*36);
quad_offset_packed(1,b[2]<<5);
render_draw_2d_triangle_strip(D_08958820,4);
render_draw_2d_triangle_strip(D_08958820+64,4);
}