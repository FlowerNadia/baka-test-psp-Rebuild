typedef struct {void (*slot[6])(void); void (*end)(void);void (*begin)(void);} DialogCallbacks;
extern DialogCallbacks scene_api;
typedef struct {u8 pad[5];u8 field5,state;} DialogState;
extern DialogState asset_load_state;
void asset_reset_load_steps(void); s32 asset_load_group6_step(s32,s32);s32 asset_decode_slice_step(s32,s32,s32);
u8 asset_load_group6_slices_step(s32 a,s32 b,s32 c,s32 d,s32 e) {
 s32 id=a&65535;
 scene_api.begin();
 if(id>=26) {asset_reset_load_steps();scene_api.end();return 1;}
 if(asset_load_state.state==0){
 if(asset_load_group6_step(id,b)) {
 asset_load_state.state=asset_load_state.state+1; asset_load_state.field5=0;scene_api.begin();
 }
 zero: scene_api.begin();return 0;
 }
 if(asset_load_state.state==1) {
 if(asset_decode_slice_step(b+d,c,e)) {
 asset_reset_load_steps();scene_api.end();return 1;
 }
 goto zero;
 }
 asset_reset_load_steps();scene_api.end();return 1;
}