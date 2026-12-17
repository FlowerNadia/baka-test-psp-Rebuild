typedef struct {u8 pad[0x14];void(*reset)(s32);} OpsD;
typedef struct {u8 pad[0x48];s32(*first)(void*,s32,s32);s32(*second)(void*,s32,s32);} OpsE;
typedef struct {u8 pad[0x234];u8*ptr;} ObjD;
extern OpsD pad_api;extern OpsE D_0893C00C;
extern u8 board_scene_state[];extern ObjD D_08B0FEF8;
extern s32 audio_channel0_transition_step(s32,s32,s32,s32);
s32 battle_fade_in_step(void){s32 a,b,c;pad_api.reset(0);
a=D_0893C00C.first(board_scene_state+0x3E,8,255)&255;
b=(a+D_0893C00C.first((u8*)&D_08B0FEF8+8,8,255))&255;
c=(b+D_0893C00C.second(D_08B0FEF8.ptr+0x24,8,0))&255;
return ((c+audio_channel0_transition_step(5,0,8,255))&255)==4;
}