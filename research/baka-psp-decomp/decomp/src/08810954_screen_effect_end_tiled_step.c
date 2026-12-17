extern struct {u8 pad[0x13c];u16 value;} scenario_session;
extern void screen_effect_clear(void);
extern f32 math_sin_f32(f32);
extern f32 D_08AEEBE8[];
extern void scenario_advance_wave_phase(void);
extern void slot_bind_selected_texture(s32,s32,s32);
extern void scenario_draw_wave_strips(s32,s32,s32,s32);
s32 screen_effect_end_tiled_step(s32 a){if((u8)a==0){s32 v=scenario_session.value-32;scenario_session.value=v;if((u16)v>=256){screen_effect_clear();return 1;}}else{scenario_session.value=0;screen_effect_clear();return 1;}return 0;}
s32 screen_effect_clamp_tile_parameter(s32 a,s32 b,s32 c){s32 n=(u16)a; s32 x=(u16)c,y=(u16)b; s32 t=(x-y)*(255-n);s32 r=(u16)(x+((t+((u32)(t>>7)>>25))>>7));if(x>=y){if(r>=x)return x;return r;}if(x>=r)r=x;return r;}
void sine_table_init(void){f32*p=D_08AEEBE8;s32 i=0;do{*p=math_sin_f32((f32)i*6.2831855f*0.00390625f);i++;p++;}while(i<256);}
void scenario_draw_slot1_wave(s32 a,s32 b,s32 c){s32 n=(u8)a;s32 x=(s16)b,y=(s16)c;scenario_advance_wave_phase();slot_bind_selected_texture(1,1,1);scenario_draw_wave_strips(n,-1,x,y);}
