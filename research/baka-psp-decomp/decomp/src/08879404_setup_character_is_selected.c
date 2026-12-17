extern u8 setup_scene_state[];
extern void setup_reset_character_sprite_frame(u8);
extern void setup_set_character_animation(u8,s32);
f32*vec4_copy(f32*a,const f32*b){f32 x=b[0],y=b[1],z=b[2],w=b[3];a[0]=x;a[1]=y;a[2]=z;a[3]=w;return a;}
void setup_undo_character(void){u8 n; setup_scene_state[0x36]--; n=setup_scene_state[0x44+setup_scene_state[0x36]];setup_scene_state[0x48+n]=255;setup_reset_character_sprite_frame(n);setup_set_character_animation(n,0);setup_scene_state[0x35]=n;setup_scene_state[0x44+setup_scene_state[0x36]]=255;*(u16*)(setup_scene_state+setup_scene_state[0x36]*2+0x3c)=0;}
u8 setup_character_selection_index(u8 n){u8 i;if(n<9){for(i=0;i<setup_scene_state[0x36];i++){if(n==setup_scene_state[0x44+i])return i;}return setup_scene_state[0x36];}return 9;}
s32 setup_character_is_selected(u8 n){s32 i;if(n<9){for(i=0;i<setup_scene_state[0x36];i++){if(n==setup_scene_state[0x44+i])return 1;}}return 0;}