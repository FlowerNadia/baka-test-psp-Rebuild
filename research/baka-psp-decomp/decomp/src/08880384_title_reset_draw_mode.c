typedef struct {u8 pad[0xb0];u8 mode;u8 p1[0x1f];s32 value;} State5;
extern State5 options_scene_state;extern u8 D_0895B7F4[];
typedef struct {u8 p0[0x58];u8 b58,b59,b5a,b5b;u16 h5c,h5e;u8 b60,b61,b62;u8 p63[0x52];u8 bb5;u8 pb6[2];u8 bb8;u8 pb9[3];u16 hbc;} Reset5;
extern Reset5 title_scene_state;
extern void input_map_init(void*),runtime_register_exit_node(void*);
void options_construct_input_maps(void){input_map_init(&options_scene_state);input_map_init((u8*)&options_scene_state+0x58);runtime_register_exit_node(D_0895B7F4);}

void title_reset_draw_mode(u8 a){title_scene_state.bb5=a;title_scene_state.bb8=0;title_scene_state.hbc=0;title_scene_state.b58=0;title_scene_state.b59=0;title_scene_state.b5a=0;title_scene_state.b5b=0;title_scene_state.b61=0;title_scene_state.b62=0;if(a==1){title_scene_state.h5c=255;title_scene_state.h5e=0;}else if(a==2){title_scene_state.h5c=0;title_scene_state.h5e=255;}}
extern void(*options_state_handlers[])(void);
s32 options_dispatch_state(void){options_state_handlers[options_scene_state.mode]();return options_scene_state.value!=0;}
extern struct {void*pad[5];void(*set)(s32);void*pad18[11];s32(*get)(void);} scene_api;
extern void options_draw_scene(void);
void scene_7_tick(void){if(options_dispatch_state()){scene_api.set(scene_api.get());return;}options_draw_scene();}
