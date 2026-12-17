extern u16 sprite_turn_phases[];extern f32 sprite_turn_angles[];
extern u8 ui_pulse_phases[];extern u16 ui_pulse_set_index,ui_pulse_direction_mask;
void sprite_trail_clear(void*,s32);void sprite_turn_cache_quad(s32,u16);
s32 sprite_turn_get_phase(s32 a){s32 i=a&255;if(i>=2)return 0;return sprite_turn_phases[i];}
static inline f32 angle(s32 n){s32 v=n&255&255;if(v==0||v==255)return 0.f;else if(v<128)return ((f32)v*3.1415927f)/127.f;else return ((f32)(255-v)*-3.1415927f)/127.f;}
void sprite_turn_update_angle(s32 a){s32 i=a&255;if(i<2)sprite_turn_angles[i]=angle(sprite_turn_phases[i]);}
void sprite_turn_init(u8 a,u16 b,u16 c){if(a<2){sprite_turn_cache_quad(a,b);sprite_turn_angles[a]=0.f;sprite_turn_phases[a]=c;}}
void ui_pulse_pair_init(u8 a){sprite_trail_clear(ui_pulse_phases,16);ui_pulse_set_index=a&255;ui_pulse_direction_mask=0;}