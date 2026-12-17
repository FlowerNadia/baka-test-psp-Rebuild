extern u8 options_scene_state[], D_0895B7F4[],title_scene_state[];
extern void input_map_init(void*),runtime_register_exit_node(void*);
void options_construct_input_maps(void){input_map_init(options_scene_state);input_map_init(options_scene_state+0x58);runtime_register_exit_node(D_0895B7F4);}
#define B5(n) title_scene_state[n]
#define H5(n) (*(u16*)(title_scene_state+(n)))
void title_reset_draw_mode(u8 a){B5(0xb5)=a;B5(0xb8)=0;H5(0xbc)=0;B5(0x58)=0;B5(0x59)=0;B5(0x5a)=0;B5(0x5b)=0;B5(0x61)=0;B5(0x62)=0;if(a==1){H5(0x5c)=255;H5(0x5e)=0;}else if(a==2){H5(0x5c)=0;H5(0x5e)=255;}}
extern void(*options_state_handlers[])(void);
s32 options_dispatch_state(void){options_state_handlers[options_scene_state[0xb0]]();return *(s32*)(options_scene_state+0xd0)!=0;}
extern struct {void*pad[5];void(*set)(s32);void*pad18[11];s32(*get)(void);} scene_api;
extern void options_draw_scene(void);
void scene_7_tick(void){if(options_dispatch_state()){scene_api.set(scene_api.get());return;}options_draw_scene();}
