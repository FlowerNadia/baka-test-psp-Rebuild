void sound_play_rotating_effect(s32);s32 snapshot_slot_available(s32,s32);void libc_copy_bytes(void*,void*,s32);
extern s8 snapshot_skip_next_capture;extern struct {s32 a,b;} snapshot_last_indices;
extern struct {char p[32];s16 x,y;} snapshot_menu_state;
extern char snapshot_staging_buffer[],snapshot_slot_banks[];typedef struct {u8 pad[0x104];u8 active;} Rec;extern Rec snapshot_preview_banks;
u8 snapshot_stage_load(s32 a,s32 b){
s32 x=a&255,y=b&255;s8 v;
if(snapshot_slot_available(x,y)){
sound_play_rotating_effect(0);
libc_copy_bytes(snapshot_staging_buffer,(void*)(x*0x3800+y*0xE00+(u32)snapshot_slot_banks),0xE00);
snapshot_menu_state.x=0;snapshot_menu_state.y=0;
v=0;
if(x==1)goto check;
goto finish;
}
sound_play_rotating_effect(3);return 0;
check:if(((Rec*)(x*0x480+y*0x120+(u32)&snapshot_preview_banks))->active==1 && y==snapshot_last_indices.b)v=1;
finish:snapshot_skip_next_capture=v;return 1;
}