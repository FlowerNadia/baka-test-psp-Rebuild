typedef struct{s16 x,y;} SPos;
typedef struct{u8 pad00[0x40];f32 zoom;u8 pad44[0x64];u8 object[0x98];} UiState;
typedef struct{u8 pad00[0x28];s32(*approach)(s16,s16*,s8);u8 rest[0x40];} UiOps;
extern UiState board_scene_state;extern UiOps D_0893C00C;
s32 board_tile_pixel_x(s32);s32 board_tile_pixel_y(s32);s32 libc_abs_s32(s32);
s16 board_motion_get_pixel_x(void*);s16 board_motion_get_pixel_y(void*);void board_motion_set_pixel_xy(void*,s16,s16);
void board_pan_toward_tile(s32 arg){s32 id=arg&255;s32 first=board_tile_pixel_x(id);s32 second=board_tile_pixel_y(id);
s16 targetX=first+64; s16 targetY=second+32;f32 d=1.f-board_scene_state.zoom;
targetX-=(f32)targetX*d;targetY-=(f32)targetY*d+2.f;targetX-=240;targetY-=136;
void*obj=board_scene_state.object;SPos p;p.x=board_motion_get_pixel_x(obj);p.y=board_motion_get_pixel_y(obj);
if(D_0893C00C.approach(targetX,&p.x,(s8)((targetX-p.x)/libc_abs_s32(targetX-p.x))))p.x=targetX;
if(D_0893C00C.approach(targetY,&p.y,(s8)((targetY-p.y)/libc_abs_s32(targetY-p.y))))p.y=targetY;
board_motion_set_pixel_xy(obj,p.x,p.y);}