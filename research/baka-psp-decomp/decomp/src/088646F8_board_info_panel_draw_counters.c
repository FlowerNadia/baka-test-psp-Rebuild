typedef struct St5 {u8 p[6];s16 alpha,unk,fade;} St5;
extern u8 D_00FFFFFF[],board_scene_state[];
void sprite_draw_id_at(s32,s32,s32,s32,u32);
void ui_draw_decimal_at(s32,s32,s32,s32,u32,s32,s32);
void board_info_panel_draw_counters(St5*a,s16 x,s16 y,u32 color) {
 s16 alpha,fade,px,py,x1;u32 c;s8 n;
 alpha=a->alpha;
 if(alpha>0){fade=a->fade;if(fade>0){
 c=((s16)(alpha*fade/255)<<24)|(color&(u32)D_00FFFFFF);
 x1=x+0x1a;
 sprite_draw_id_at(0x14,x1,(s16)(y+0x2e),0xffff,c);
 sprite_draw_id_at(0x16,x1,(s16)(y+0x46),0xffff,c);
 sprite_draw_id_at(0x17,(s16)(x+0x20),(s16)(y+0x70),0xffff,c);
 n=board_scene_state[0x49]-board_scene_state[0x47];px=x+0x4c;py=(u32)y+0x2e;
 if(n>0)ui_draw_decimal_at(9,n-1,px,py,c,0,2);
 else ui_draw_decimal_at(9,0,px,py,c,0,2);
 ui_draw_decimal_at(9,board_scene_state[0x48],(s16)(x+0x44),(s16)((u32)y+0x46),c,0,3);
 }}
}
