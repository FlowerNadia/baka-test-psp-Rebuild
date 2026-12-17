typedef struct{u8 pad[0x4c];s32 (*check)(void*,s32,s32);} CallbackSet;
extern CallbackSet D_0893C00C;
extern u8 title_scene_state[];
s32 title_fade_selection_out(void){s32 a;a=D_0893C00C.check(title_scene_state+0x74,16,0);switch(((a+D_0893C00C.check(title_scene_state+0x76,16,0))&255)<2){case 0:return 1;default:return 0;}}