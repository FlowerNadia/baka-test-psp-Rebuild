typedef struct {u8 pad0[0x37];u8 count;u8 gap[0x64c-0x38];u8 state,flag,pad64e,mode;u8 pad650[6];u16 value;u8 flag658;u8 pad659[15];s8 ids[4];s16 amounts[16];u32 entries[1];} State;
typedef struct {u8 pad[0x4c];s32(*poll)(void*,s32,s32);} Api;
extern State setup_scene_state;extern Api D_0893C00C;
extern s32 setup_step_position_to_target(void*,s8,s16,s32);
void setup_settle_order_positions(void){s32 total=0;total=D_0893C00C.poll(&setup_scene_state.value,16,0);s32 i;for(i=0;i<setup_scene_state.count;i++){if(setup_step_position_to_target(&setup_scene_state.entries[i],setup_scene_state.ids[i],setup_scene_state.amounts[i],1))total=(total+1)&255;}if(total>=setup_scene_state.count+1){setup_scene_state.flag=0;setup_scene_state.mode=2;setup_scene_state.flag658=0;setup_scene_state.state=7;}}