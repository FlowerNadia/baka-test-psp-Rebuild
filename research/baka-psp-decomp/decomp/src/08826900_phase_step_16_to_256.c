extern s32 texture_upload_resident_slices_step(s32,s32);extern void texture_upload_resident_palette(s32,s32);extern void asset_reset_load_steps(void);
typedef struct{u8 pad[160];s32 field;} State;extern State sprite_resource_table;extern volatile u16 sprite_turn_phases[2];extern void sprite_turn_update_angle(s32);
extern s32 voice_enabled_for_character(s32);extern void voice_play_dialogue_id(s32);
s32 phase_step_16_to_256(u16*p){s32 v=*p+16;*p=v;if((v&65535)>=256){*p=256;return 1;}return 0;}
s32 sprite_upload_bank10_step(void){if(texture_upload_resident_slices_step(8,sprite_resource_table.field)){texture_upload_resident_palette(26,sprite_resource_table.field);asset_reset_load_steps();return 1;}return 0;}
s32 sprite_turn_advance(s32 a,s32 b,s32 c){s32 n=a&255;s32 limit=b&65535;s32 step=c&65535;if(n>=2)return 1;{sprite_turn_phases[n]+=step;if(sprite_turn_phases[n]>=limit){sprite_turn_phases[n]=limit;sprite_turn_update_angle(n);return 1;}sprite_turn_update_angle(n);return 0;}return 1;}
s32 voice_try_play_for_character(u16 a,u8 b){s32 x=a&65535;if(x<0xac3&&voice_enabled_for_character(b&255)){voice_play_dialogue_id(x);return 1;}return 0;}