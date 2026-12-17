/* Narrow locals before call can pair both sign extensions rather than interleave final sums. */
extern s32 sprite_resource_table[];
typedef struct {u8 pad[64];f32 scale;u8 q[6];u8 index;} RS;
extern RS board_scene_state;
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(s32,s32,s32);
extern s32 board_tile_id(s32);
extern void sprite_draw_centered_scale(s32,s32,s32,s32,s32,f32);
extern void sprite_draw_centered_scaled_uv(s32,s32,s32,s32,s32,f32);
extern void board_draw_property_base(s32,s16,s16,s32);
void board_draw_tile_base(u16 a,s16 x,s16 y,s32 b){s32 n,k;s16 ix,iy;f32 dx,dy;
n=board_tile_id((u8)a);
if(n<10){k=n+44;sprite_set_active_resource(k);texture_bind_with_offsets(sprite_resource_table[k*4]+12,1,1);
dx=(board_scene_state.scale*128.0f-128.0f)*0.5f;
dy=(board_scene_state.scale*64.0f-64.0f)*0.5f;
ix=(s16)(s32)dx;iy=(s16)(s32)dy;
sprite_draw_centered_scale(1,(x+(s16)ix)&65535,(y+(s16)iy)&65535,65535,-1,board_scene_state.scale);
if(n>0&&n<5){sprite_set_active_resource(77);texture_bind_with_offsets(sprite_resource_table[308]+12,0,0);
ix=(s32)(board_scene_state.scale*32.0f);iy=(s32)(board_scene_state.scale*18.0f);
sprite_draw_centered_scaled_uv(331,((board_scene_state.index&3)<<6)+(((u32)board_scene_state.index>>2)*0x200000),(x+(s16)ix)&65535,(y+(s16)iy)&65535,-1,board_scene_state.scale);
}}else board_draw_property_base(a,x,y,b);}