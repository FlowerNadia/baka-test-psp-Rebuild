#define F(p,t,o) (*(t*)((char*)(p)+(o)))
extern s32 D_08957940,dialogue_script_state;
typedef struct{void *f[6];void(*clear)(void*);} Ops;
extern Ops noise_texture_ops;
extern void render_set_vertex_depth(s32);
extern s16 script_test_local_flag(u16);
extern void choice_anim_set_amplitude(s32);
extern s32 wave_items_step(void*,s32);
void scenario_init_noise_overlay(void){F(&D_08957940,s32,0x400)=0;noise_texture_ops.clear(&D_08957940);}
void scenario_draw_noise_overlay(void){render_set_vertex_depth(5);((void(*)(void*,s32,s32,s32,s32,s32))noise_texture_ops.f[1])(&D_08957940,0,0,65535,4,F(&dialogue_script_state,s16,0x1ba)&255);}
s32 script_local_flag_meets_threshold(void){if((s16)script_test_local_flag(F(F(&dialogue_script_state,void*,4),u16,2)) >= (s16)F(F(&dialogue_script_state,void*,4),u16,4))return 1;return 0;}
s32 choice_step_selected_animation(void){s32 r;choice_anim_set_amplitude(0x88);r=wave_items_step((char*)&dialogue_script_state+0x118+F(&dialogue_script_state,s16,0xf0)*12,0)!=0;F((char*)&dialogue_script_state+F(&dialogue_script_state,s16,0xf0)*20,u16,0x5e)=F((char*)&dialogue_script_state+F(&dialogue_script_state,s16,0xf0)*12,u16,0x122);return r;}