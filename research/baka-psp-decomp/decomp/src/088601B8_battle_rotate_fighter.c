extern u8 D_08B0FEF8[];
extern u8 D_0893C00C[];
#define H (*(s16 *)(D_08B0FEF8+0x12))
s32 libc_abs_s32(s32);
s32 battle_step_popup_scale(void);
s32 board_finish_voice_if_ready(void);
void *battle_get_fighter(s32);
s32 battle_step_hit_motion(void) {
 s32 done=0, dir=1; u8 n;
 if(D_08B0FEF8[5]==1) dir=-1;
 H += dir*6;
 if(libc_abs_s32(H)>=140) {H=dir*140; done=1;}
 n=done+battle_step_popup_scale();
 n+=board_finish_voice_if_ready();
 return n==3;
}
void battle_rotate_fighter(s32 a) {
 f32 *p; f32 x; a &=255;
 p=(f32 *)((u8 *)battle_get_fighter(a)+24);
 x=*p+8.0f; *p=x;
 if(!(x<360.0f)) {p=(f32 *)((u8 *)battle_get_fighter(a)+24); *p-=360.0f;}
}
void battle_step_defender_arc(void) {
 ((s32 (*)(void *,s32,s32))(*(void **)(D_0893C00C+0x48)))(D_08B0FEF8+0x292,8,128);
}
s32 battle_recenter_fighters(void) {
 if(D_08B0FEF8[5]==1) {H+=6; if(H>=0) {H=0;return 1;}}
 else {H-=6; if(H<=0) {H=0;return 1;}}
 return 0;
}