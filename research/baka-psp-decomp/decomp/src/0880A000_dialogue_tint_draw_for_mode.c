typedef struct {u8 pad[0xC70];s32 timer;u8 rest[12];} S9E;
extern S9E dialogue_script_state;
extern u8 scenario_modes[8];
extern s32 D_089309E0[4],D_089309F0[4];
extern s32 dialogue_tint_draw(s32,s32);
extern void (*scene_api[22])(void);
typedef struct {u8 p[12];s32 a;u8 q[16];s32 b;} Data98;
typedef struct {u8 p[128];Data98*data;} Root98;
extern Root98 sprite_resource_table;
extern s32 resource_get_slice_ptr(s32);
extern void sceKernelDcacheWritebackRange(s32,s32),screen_effect_clear(void),screen_effect_set(s32,s32,s32);
s32 dialogue_timer_count_up(s32 a,s32 b){s32 n=dialogue_script_state.timer+a; s32 r=0;dialogue_script_state.timer=n;if(n>=b){if(b)r=-b;dialogue_script_state.timer=r;return 1;}return 0;}
s32 dialogue_timer_countdown(s32 a,s32 b){s32 k=-b; s32 n=dialogue_script_state.timer-a;dialogue_script_state.timer=n;if(k>=n){dialogue_script_state.timer=k;return 1;}return 0;}
s32 dialogue_tint_draw_for_mode(s32 a){s32 n=a&255;s32 r=1;if(scenario_modes[3]==n&&n==1)r=dialogue_tint_draw(D_089309E0[scenario_modes[3]],D_089309F0[scenario_modes[3]]);return r;}
s32 screen_effect_init_wave_texture(void){scene_api[7]();sprite_resource_table.data->a=resource_get_slice_ptr(6);sprite_resource_table.data->b=resource_get_slice_ptr(24);sceKernelDcacheWritebackRange(resource_get_slice_ptr(6),0x8800);sceKernelDcacheWritebackRange(resource_get_slice_ptr(24),0x400);screen_effect_clear();screen_effect_set(2,0,0);scene_api[6]();return 1;}