extern s32 slot_prepare_image(s32,u16),slot_show_image_step(s32,u16,s32);
extern void choice_anim_set_amplitude(s32),choice_items_init_wave(void*,s32,s32,s32,s32);
extern s32 wave_items_step(void*,s32);
extern void memset(void*,s32,u32),texture_upload_region(void*,void*);
typedef struct {u8 pad0[6];u8 b6;u8 pad7[5];u8 bc;u8 padd[7];s16 a14,a16;u8 pad18[4];s16 a1c,a1e;u8 pad20[3];u8 state;u8 pad24[2];u8 f26,f27;u8 pad28[4];u8 r2c[12],r38[12];u8 *cursor;u8 tail[16];} Obj;
extern Obj board_reaction_state;
extern u8 *asset_shared_scratch;
extern struct {u8 pad[0x3f0];void*a;u8 gap[12];void*b;} sprite_resource_table;
extern struct {u8 pad[0x4c];s32(*fn)(s16*,s32,s32);} D_0893C00C;
static inline u8 step(s16*p){return D_0893C00C.fn(p,32,0)!=0;}
static inline void play(void*p,u8 one){choice_anim_set_amplitude(296);choice_items_init_wave(p,1,0,one,0);}
static inline u8 ready(void*p,s32 active){u8 r=1;if(active)r=wave_items_step(p,0)!=0;return r;}
void scene_op_hide_both_slots(void){
u8 n,m; s32 a,b; s32 state=board_reaction_state.state;
switch(state){
case 0:board_reaction_state.state=1;break;
case 1:if(slot_prepare_image(0,65535))board_reaction_state.state=2;break;
case 2:if(slot_prepare_image(5,65535)){board_reaction_state.b6=0;board_reaction_state.bc=0;board_reaction_state.state=3;}break;
case 3:
n=0;n+=step(&board_reaction_state.a1c);
n+=step(&board_reaction_state.a1e);
n+=step(&board_reaction_state.a14);
n+=step(&board_reaction_state.a16);
if(n>=4)board_reaction_state.state=4;break;
case 4:
n=0;n+=slot_show_image_step(0,65535,32)!=0;n+=slot_show_image_step(5,65535,32)!=0;
if(n>=2){
if(board_reaction_state.f26){play(board_reaction_state.r2c,1);}
if(board_reaction_state.f27){play(board_reaction_state.r38,1);}
board_reaction_state.state=5;
}break;
case 5:
choice_anim_set_amplitude(296);n=0;n+=ready(board_reaction_state.r2c,board_reaction_state.f26);
n+=ready(board_reaction_state.r38,board_reaction_state.f27);if(n>=2)board_reaction_state.state=6;break;
default:
board_reaction_state.state=0;
if(board_reaction_state.a14==0){memset(asset_shared_scratch,0,8192);texture_upload_region(sprite_resource_table.a,asset_shared_scratch);}
if(board_reaction_state.a16==0){memset(asset_shared_scratch+8192,0,8192);texture_upload_region(sprite_resource_table.b,asset_shared_scratch+8192);}
board_reaction_state.cursor+=4;break;
}}