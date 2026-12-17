typedef struct {u8 pad[0x418];s16 value;} StateED;
typedef struct {u8 pad[0x1BA];s16 step;} StateAE;
extern StateED D_08957940;extern StateAE dialogue_script_state;
extern s32(*noise_texture_ops[])(StateED*,s32,s32);
s32 scenario_step_noise_level(u8 a,s16 b){if(a)dialogue_script_state.step=(u8)a;if(D_08957940.value<b){if(noise_texture_ops[4](&D_08957940,4,b))return 1;goto fail;}if(b<D_08957940.value){if(noise_texture_ops[5](&D_08957940,4,b))return 1;goto fail;}return 1;fail:return 0;}