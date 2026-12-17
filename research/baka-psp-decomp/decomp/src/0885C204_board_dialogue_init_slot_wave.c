extern void choice_anim_set_amplitude(s32);extern void choice_items_init_wave(s32,s32,s32,s32,s32);
void board_dialogue_init_slot_wave(s32 a,s32 b){u8 n=b&255;if(a){choice_anim_set_amplitude(296);choice_items_init_wave(a,1,0,n,0);}}
typedef struct {u8 state;u8 pad1[4];u8 done;u8 pad6[0x1a];u16 count;u8 pad22[0x2a];void*handle;u8 pad50[8];} StateFE;extern StateFE board_reaction_state;
typedef struct {u8 pad[0x15f6];u8 enabled;u8 pad1;u8 mode;u8 pad2[7];u8 flags[13];} FlagsBA;extern FlagsBA system_save_live;
extern void voice_play_dialogue_id(s32);
void scene_play_relative_voice(u8 a,u16 b){u16 n;if(board_reaction_state.count<2755&&b<2755){n=board_reaction_state.count+b;if(n<2755&&a<13&&system_save_live.enabled&&system_save_live.mode!=1&&(system_save_live.mode!=2||system_save_live.flags[a]))voice_play_dialogue_id(n);}}
extern void (*board_reaction_phase_table[])(void);
u8 board_dialogue_tick(void){board_reaction_phase_table[board_reaction_state.state]();if(board_reaction_state.done)return 1;return 0;}
extern void *memset(void*,s32,s32);extern void texture_upload_region(s32,void*);extern u8 *asset_shared_scratch;
typedef struct {u8 pad[0x3f0];s32 first;u8 pad2[12];s32 second;} GlobalA9;
extern GlobalA9 sprite_resource_table;extern void (*game_heap_api[])(void*);
void board_reaction_reset(void){memset(asset_shared_scratch,0,0x4000);texture_upload_region(sprite_resource_table.first,asset_shared_scratch);texture_upload_region(sprite_resource_table.second,asset_shared_scratch+0x2000);if(board_reaction_state.handle){game_heap_api[3](board_reaction_state.handle);board_reaction_state.handle=0;}memset(&board_reaction_state,0,0x54);}