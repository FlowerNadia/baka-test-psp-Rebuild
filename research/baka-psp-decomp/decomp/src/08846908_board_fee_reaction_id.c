typedef struct{u8 p[0x80];u8 flag;u8 p81[0xb3];s32 handle;} Data;
extern Data board_scene_state;
extern void memset(void*,s32,s32),text_block_init(s32,s32,s32,s32,s32,s32),text_block_append_group(s32,s32,void*,s32,s32),text_block_build_texture(s32);
void board_landing_reset(s32 a){s32 t=a&255;Data*p=&board_scene_state;memset((u8*)p+128,0,40);p->flag=t;}
void board_build_equipment_acquire_prompt(void){u16 pos[4];pos[0]=0x49;pos[1]=0x31;pos[2]=65535;pos[3]=65535;text_block_init(board_scene_state.handle,0,14,0,0,61);text_block_append_group(board_scene_state.handle,0,pos,172,194);text_block_build_texture(board_scene_state.handle);}
extern u8 board_player_table[];
extern s32*items_get_or_default(void*,s32);
s32 board_fee_reaction_id(s32 a,u32 b){s32 v=*items_get_or_default(board_player_table,a&255);if((u32)v<b)return 36;if(v<=0)v=1;{f32 f=(f32)(s32)b;if((s32)b<0)f+=4294967296.0f;do{if((f/(f32)v)<0.7f)break;return 35;}while(0);return 255;}}
typedef struct{u8 pad[0x48];s32(*read)(void*,s32,s32);} Ops;
typedef struct{u8 pad[6];u8 a,b,index,count;u8 p[0x22];u16 values[12];} State;
extern Ops D_0893C00C;extern State board_intro_state;
s32 board_intro_reveal_step(void){s32 n;D_0893C00C.read((u8*)&board_intro_state+6,16,255);n=board_intro_state.index;if(n<board_intro_state.count){board_intro_state.index=n+D_0893C00C.read(&board_intro_state.values[n],6,64);return 0;}return 1;}
