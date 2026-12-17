extern s32 scenario_load_and_select(s32,u16);extern void scenario_release_buffers(void);
extern u8 scenario_modes,dialogue_script_state[];
typedef struct{u8 pad[4];u16 id;u8 gap[8];u8 state;} Data;
extern Data game_runtime_flags;extern s32 scenario_file_buffer;
typedef struct{void*pad[5];void(*consume)(s32);void*gap[11];s32(*get)(void);} API;
extern API scene_api;
s32 scenario_load_initial_step(void){
if(scenario_modes==0){
if(game_runtime_flags.id<85){if(scenario_load_and_select(scenario_file_buffer,game_runtime_flags.id))goto failed;goto done;}
scenario_release_buffers();game_runtime_flags.state=0;dialogue_script_state[0xc5c]=0;scene_api.consume(scene_api.get());return 1;
}dialogue_script_state[0xc5c]=4;return 0;
failed:dialogue_script_state[0xc5c]=4;
done:return 0;
}