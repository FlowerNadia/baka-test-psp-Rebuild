typedef struct {u8 bytes[8];} State;extern State character_sprite_frame_states[];extern s32 D_08935EE8[];extern struct {s32 words[8];} D_08958B20[];extern struct {void*pad[13];void(*f)(s32,void*);} D_0893C00C;extern void memset(void*,s32,s32);
u8 character_frame_state_frame(u8 n){if(n<9)return character_sprite_frame_states[n].bytes[2];return 0;}
s32 character_frame_packed_uv(u8 n){if(n<9)return D_08935EE8[n]+(character_sprite_frame_states[n].bytes[2]<<6);return 0;}
void character_frame_state_step(u8 n){if(n<9)D_0893C00C.f(D_08958B20[n].words[1],&character_sprite_frame_states[n]);}
void character_frame_state_reset(u8 n){if(n<9)memset(&character_sprite_frame_states[n],0,8);}