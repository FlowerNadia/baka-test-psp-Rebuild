/* identical to battle_step_hit_motion (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[5]; u8 mode; u8 pad2[12]; s16 h;} State;
extern State D_08B0FEF8;
typedef s32 (*CB)(void *,s32,s32); typedef struct {u8 pad[72]; CB cb;} Table; extern Table D_0893C00C;
#define H D_08B0FEF8.h
s32 libc_abs_s32(s32);
s32 board_finish_voice_if_ready(void);
s32 battle_step_popup_scale(void);
void *battle_get_fighter(s32);
s32 battle_step_outcome4_motion(void) {
 s32 done=0, dir=1; u8 n;
 if(D_08B0FEF8.mode==1) dir=-1;
 H += dir*6;
 if(libc_abs_s32(H)>=140) {H=dir*140; done=1;}
 n=done+board_finish_voice_if_ready();
 n+=battle_step_popup_scale();
 return n==3;
}
void battle_rotate_fighter(s32 a) {
 f32 *p; f32 x; a &=255;
 p=(f32 *)((u8 *)battle_get_fighter(a)+24);
 x=*p+8.0f; *p=x;
 if(!(x<360.0f)) {p=(f32 *)((u8 *)battle_get_fighter(a)+24); *p-=360.0f;}
}
void battle_step_defender_arc(void) {
 D_0893C00C.cb((u8 *)&D_08B0FEF8+0x292,8,128);
}
s32 battle_recenter_fighters(void) {
 s16 t;
 if(D_08B0FEF8.mode==1) {t=H+6; H=t; if(t>=0) {H=0;return 1;}}
 else {t=H-6; H=t; if(t<=0) {H=0;return 1;}}
 return 0;
}