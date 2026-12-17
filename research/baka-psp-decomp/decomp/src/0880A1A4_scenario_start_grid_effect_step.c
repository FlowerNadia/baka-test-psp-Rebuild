typedef struct {u8 p[0x1d8];s16 a,b;} State;
typedef struct {void *p[5];void (*set)(s32);void *q[14];s32 (*get)(void);} Api;
extern State dialogue_script_state;extern Api D_0893C00C;extern s32 D_08963400;extern s32 scenario_step_grid_intensity(u8);
s32 scenario_start_grid_effect_step(u8 a,u8 mode){switch(D_08963400){case 0:D_0893C00C.set(D_0893C00C.get());dialogue_script_state.a=(u8)a;dialogue_script_state.b=0;if(mode==0 || mode==2){s16 v;u8 old=mode;D_08963400=0;v=0;mode=1;if(old==2)v=255;dialogue_script_state.b=v;return mode;}D_08963400++;return 0;case 1:mode=1;if(scenario_step_grid_intensity(1)){D_08963400=0;return mode;}return 0;default:D_08963400=0;dialogue_script_state.a=(u8)a;dialogue_script_state.b=0;return 1;}}
