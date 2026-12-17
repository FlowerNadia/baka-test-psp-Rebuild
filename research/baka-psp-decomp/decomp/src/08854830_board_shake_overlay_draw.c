typedef struct {s32 unk;f32 value;s16 x,y;} Config;
extern Config board_shake_overlay_state;
extern void *sprite_resource_table[];
extern s32 D_00FFFFFF;
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void *,s32,s32);
extern void sprite_draw_centered_scale(s32,u16,u16,s32,s32,f32);
void board_shake_overlay_draw(void){s16 x; s32 color; s16 y; color=((255-(u16)(s32)(board_shake_overlay_state.value*255.f))<<24)|(s32)&D_00FFFFFF; x=board_shake_overlay_state.x+124; y=board_shake_overlay_state.y+108;
sprite_set_active_resource(74);
texture_bind_with_offsets((void*)((s32)sprite_resource_table[0x128]+12),1,1);
{f32 scale=board_shake_overlay_state.value+1.f; u16 xx=x; u16 yy=y; sprite_draw_centered_scale(274,xx,yy,-1,color,scale);}
}