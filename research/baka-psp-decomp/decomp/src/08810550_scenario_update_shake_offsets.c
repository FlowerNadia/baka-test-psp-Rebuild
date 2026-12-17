typedef struct {u8 pad[0x19c];s16 x,y;u8 gap[4];u8 count;s8 strength;} State8;
extern State8 dialogue_script_state;extern u8 scenario_modes[];
typedef struct {void*pad[12];s32(*get)(void);} API8A;
typedef struct {void*pad[5];void(*seed)(s32);s32(*random)(s32);} API8B;
extern API8A scene_api;extern API8B D_0893C00C;
static inline s16 scale8(s32 strength){if(strength<61){s16 t=4;if(strength!=60)t=(strength*4)/60;return t;}else{s16 x=8;if(strength!=100)x=((strength*4-240)/40)+4;return x;}}
void scenario_update_shake_offsets(void){s16 x=0,y=0,t;s32 n;
if(scenario_modes[3]==0){
if(dialogue_script_state.strength>0){
if(dialogue_script_state.count&1){
x=scale8(dialogue_script_state.strength);
if(x==0)x=1;
y=x;
D_0893C00C.seed(scene_api.get());n=D_0893C00C.random(3);
switch(n){case 0:x=0;break;case 1:x=-x;break;}
D_0893C00C.seed(scene_api.get()+3);n=D_0893C00C.random(3);
switch(n){case 0:y=0;break;case 1:y=-y;break;}
dialogue_script_state.x=x;dialogue_script_state.y=y;
}
dialogue_script_state.count++;
}else{dialogue_script_state.x=0;dialogue_script_state.y=0;}
}
}
