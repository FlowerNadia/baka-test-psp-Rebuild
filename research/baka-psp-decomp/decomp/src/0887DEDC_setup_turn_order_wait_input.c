u32*init_vec4_sentinel(u32*a){a[0]=0x80000000;a[1]=0x80000000;a[2]=0x80000000;a[3]=0x80000000;return a;}
typedef struct {s32 v[16];} Matrix;
typedef struct {Matrix*base,*end,*saved;} MatrixStack;
extern s32 gum_current_mode,gum_matrix_dirty_flags[];extern Matrix *gum_current_matrix;extern MatrixStack gum_matrix_stacks[];
void gum_pop_matrix(void){if(gum_current_matrix!=gum_matrix_stacks[gum_current_mode].base){gum_current_matrix--;gum_matrix_dirty_flags[gum_current_mode]=1;}}
void gum_push_matrix(void){Matrix*p=gum_current_matrix,*next=p+1;if(next<gum_matrix_stacks[gum_current_mode].end){gum_current_matrix=next;*next=*p;}}
extern u8 setup_scene_state[];extern s32 (*pad_api[])(s32);extern void sound_play_rotating_effect(s32);
void setup_turn_order_wait_input(void){s32 v=pad_api[4](0);if(v&0x2000){setup_scene_state[0x64e]=0;sound_play_rotating_effect(0);setup_scene_state[0x64c]=2;}else if((v&0x4000)&&setup_scene_state[4]!=2){setup_scene_state[0x64c]=0;setup_scene_state[3]=1;setup_scene_state[1]=9;}}