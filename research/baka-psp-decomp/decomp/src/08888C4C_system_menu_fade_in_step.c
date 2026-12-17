typedef struct {u8 pad[0x58];s16 x,y;u8 gap[2],index,mode;u8 data[24];} State5;
typedef struct {u8 pad[0x18];u16 count;u8 tail[66];} Rec5;
typedef s32(*Step5)(void*,s32,s32);
extern State5 system_menu_work;extern Rec5 system_menu_layouts[];extern struct{u8 pad[0x48];Step5 up,down;} D_0893C00C;
extern void cursor_step_range(void*,s32,s32,s32,s32);extern void sound_play_rotating_effect(s32);
s32 system_menu_fade_in_step(void){s32 r;if(system_menu_work.mode)system_menu_work.x=255;r=D_0893C00C.up(&system_menu_work.x,31,255);system_menu_work.y=system_menu_work.x*152/255;switch(r){default:return 1;case 0:return 0;}}
