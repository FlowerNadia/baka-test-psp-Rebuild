typedef struct {u8 pad[0x37];u8 count;u8 p[0x622];u16 timer;u8 choices[12];s8 kinds[4];s16 values[16];s32 slots[13];} State;
extern State setup_scene_state;
extern s32 (*pad_api[])(s32);
s32 setup_step_position_to_target(void*,s8,s16,s32);
void setup_pick_random_order_target(u8);
void setup_set_final_order_target(u8,u8);
#define H(o) setup_scene_state.timer
void setup_shuffle_order_positions(void){
s32 buttons=pad_api[4](0);
s32 i;
for(i=0;i<setup_scene_state.count;i++){
if(setup_step_position_to_target(&setup_scene_state.slots[i],setup_scene_state.kinds[i],setup_scene_state.values[i],0))setup_pick_random_order_target((u8)i);
}
H(0x65a)++;
if(buttons&0x8000)H(0x65a)=480;
if(H(0x65a)>=480){
for(i=0;i<setup_scene_state.count;i++)setup_set_final_order_target((u8)i,setup_scene_state.choices[i]);
H(0x65a)=0;*((u8*)&setup_scene_state+0x64c)=6;
}
}