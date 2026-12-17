typedef struct {u8 pad[0x37];u8 count;u8 pad38[0x64c-0x38];u8 state,active,pad64e[3],flag,pad652,selected;s16 a,b;u8 pad658[4],order[4],enabled[4],zero[4];s16 pad668[2],x[4],v[4],w[4];u8 pad684[8];s16 pos[4][2];} WorkE3;
extern WorkE3 setup_scene_state;
extern void memset(void*,s32,s32);
extern void setup_render_turn_order_prompt(void);
extern void setup_reset_character_animations(void);
extern void shuffle_byte_list(void*,void*,s16);
void setup_init_turn_order_panel(void) {
 u8 ids[4];s32 i;
 memset(&setup_scene_state.state,0,0x50);
 setup_render_turn_order_prompt();
 for(i=0;i<setup_scene_state.count;i++){
 setup_scene_state.pos[i][0]=240-setup_scene_state.count*32+i*64;
 setup_scene_state.pos[i][1]=42;
 setup_scene_state.v[i]=0;
 setup_scene_state.zero[i]=0;
 setup_scene_state.enabled[i]=1;
 setup_scene_state.w[i]=0;
 setup_scene_state.x[i]=setup_scene_state.pos[i][0];
 }
 setup_reset_character_animations();
 for(i=0;i<setup_scene_state.count;i++) ids[i]=i;
 shuffle_byte_list(setup_scene_state.order,ids,(s16)setup_scene_state.count);
 { s32 n=setup_scene_state.count; i=0; if(i<n) { s32 selected=setup_scene_state.selected; do { if(setup_scene_state.order[i]==0) selected=i; i++; } while(i<n); setup_scene_state.selected=selected; } }
 setup_scene_state.active=1;
 setup_scene_state.a=255; setup_scene_state.b=255;
 setup_scene_state.flag=0; setup_scene_state.state=0;
}