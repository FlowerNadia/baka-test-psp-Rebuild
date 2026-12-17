extern u8 snapshot_skip_next_capture;
extern u32 snapshot_last_indices[2];
typedef struct{u8 pad[3];u8 active;u8 slots[2][4];u8 pad2[24];s32 handle;}State;
extern State snapshot_menu_state;
extern u8 snapshot_staging_buffer[0xE00],snapshot_slot_banks[2][4][0xE00],text_capture_state[0x120],snapshot_preview_banks[2][4][0x120];
extern void snapshot_set_preview_mode(s32),snapshot_capture_session(s32),libc_copy_bytes(void*,void*,s32),sound_play_rotating_effect(s32),text_preview_render_texture(s32,s32,s32),sprite_dialog_open(s32,s32,s32,s32);
extern s8 snapshot_validate_slot(s32,s32);
static inline void helper(s32 kind,s32 slot,s32 mode){snapshot_set_preview_mode(mode);snapshot_capture_session(mode);
libc_copy_bytes(snapshot_slot_banks[kind][slot],snapshot_staging_buffer,0xE00);
libc_copy_bytes(snapshot_preview_banks[kind][slot],text_capture_state,0x120);
snapshot_menu_state.slots[kind][slot]=snapshot_validate_slot(kind,slot);
if(kind==0){sound_play_rotating_effect(0);text_preview_render_texture(0,slot,1);sprite_dialog_open(37,3,255,snapshot_menu_state.handle);snapshot_menu_state.active=1;}}
u8 snapshot_store_slot(u8 kind,u8 islot,u8 imode){s32 mode;s32 slot; s32 valid; s32 k=kind; mode=imode;
if(kind==1){if(snapshot_skip_next_capture==1){if(mode==1){snapshot_skip_next_capture=0;return 0;}}snapshot_skip_next_capture=0;snapshot_last_indices[kind]++;valid=kind<2;if(snapshot_last_indices[kind]>=3)snapshot_last_indices[kind]=0;slot=(u8)snapshot_last_indices[kind];}else{slot=islot;valid=kind<2;}
if(!valid || slot>=3){sound_play_rotating_effect(3);return 0;}
helper(k,slot,mode);return 1;}
