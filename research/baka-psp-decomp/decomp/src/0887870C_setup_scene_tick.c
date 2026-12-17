typedef struct {void (*unused[5])(void);void (*set)(s32);void (*u[10])(void);void (*push)(s32);s32 (*pop)(void);} Menu;
extern Menu scene_api;
extern u8 setup_scene_state[];
extern void (*setup_state_handlers[])(void);
extern void board_reset_scene(void),setup_draw(void);
void setup_scene_tick(void){
setup_state_handlers[setup_scene_state[0]]();
if(setup_scene_state[0]==6){
if(setup_scene_state[3]==1){
if(setup_scene_state[4]==0) scene_api.push(20); else scene_api.push(21);
scene_api.set(2);
}else{
if(setup_scene_state[4]==0){scene_api.push(20);scene_api.set(17);}else if(setup_scene_state[4]==1){scene_api.push(21);scene_api.set(19);board_reset_scene();}else if(setup_scene_state[4]==2){scene_api.set(scene_api.pop());}else{scene_api.set(0);
}}}setup_draw();
}