typedef struct {s32 a,b,c,d,e;f32 f,g;s32 h,i,j;} Info;
extern Info *items_get_or_default(void*,u8);
extern u8 board_player_table[];
extern struct {u8 pad[0x46];u8 id;} board_scene_state;
extern struct {u32 a[3];f32(*fn)(u8);} D_0893C00C;
extern u32 D_00A200F8[],D_00A200E4[];extern u8 D_00FFFFFF;
extern s32 board_tile_id(u8),board_tile_owner(u8),board_tile_kind(u8),board_player_get_checkpoint(Info*,u8),board_player_count_checkpoints(Info*),board_checkpoint_count(void);
extern void sprite_draw_tile_at(s32,void*,s16,s16,u32,u32),sprite_draw_centered_scaled_uv(s32,void*,u16,u16,u32,f32);
void board_minimap_draw_tile(u8 *obj,u8 id,s16 x,s16 y,u32 color){
Info info=*items_get_or_default(board_player_table,board_scene_state.id);
f32 f=D_0893C00C.fn(obj[4]);s32 n=board_tile_id(id);u32 *p;s16 alpha;s32 index;
if(n<10){index=n;if(index>=5)index=(u8)(n-3);else if(n>0)index=1;
p=&D_00A200F8[index];sprite_draw_tile_at(10,p,x,y,65535,color);
alpha=255-(s32)(f*255.0f);f*=3.0f;
if(board_tile_kind(id)==1){if(board_player_get_checkpoint(&info,(u8)(n-1))==0)sprite_draw_centered_scaled_uv(10,p,(u16)x,(u16)y,((u32)alpha<<24)|(color&(u32)&D_00FFFFFF),f);}
else if(board_tile_kind(id)==0){s32 a=board_player_count_checkpoints(&info);if(a==board_checkpoint_count())sprite_draw_centered_scaled_uv(10,p,(u16)x,(u16)y,((u32)alpha<<24)|(color&(u32)&D_00FFFFFF),f);}
}else{p=D_00A200E4;if(board_tile_owner(id)<4)p=(u32*)((u32)p+((board_tile_owner(id)+1)<<2));sprite_draw_tile_at(10,p,x,y,65535,color);}
}