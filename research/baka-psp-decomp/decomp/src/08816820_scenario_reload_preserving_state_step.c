extern void (*scene_api[])(void);
typedef struct {u8 p[0x10];u16 id;u8 q[0xB2-0x12];u16 current;} A;
typedef struct {u8 p[0x224];u16 a,b;u8 q[0xC5C-0x228];u8 mode;u8 r[0xC76-0xC5D];u16 id;} B;
typedef struct {u32 p;u16 id;} E;
extern A scenario_session;extern B dialogue_script_state;extern E game_runtime_flags;
extern s32 scenario_file_buffer;
extern void *asset_shared_scratch;
extern s32 scenario_load_and_select(s32,u16);
extern void scenario_draw_frame(void),scenario_reset_saved_record_list(void),scenario_init_saved_substructures(void),script_clear_label_stack(void),dialogue_sync_slot_records_to_session(void);
extern void dialogue_init_script_state(s32);
extern void libc_copy_bytes(void*,void*,s32);
s32 scenario_reload_preserving_state_step(void) {
u8 saved[28]; u32 a,b;
scene_api[7]();
if(scenario_load_and_select(scenario_file_buffer,dialogue_script_state.id)){
libc_copy_bytes(saved,(u8*)&dialogue_script_state+0x2FC,28);
libc_copy_bytes(asset_shared_scratch,(u8*)&dialogue_script_state+0x95C,0x2D8);
libc_copy_bytes(&a,(u8*)&scenario_session+0xA0,4);
libc_copy_bytes(&b,(u8*)&scenario_session+0xA4,4);
scenario_reset_saved_record_list();scenario_init_saved_substructures();script_clear_label_stack();
scenario_session.current=dialogue_script_state.id;
scenario_session.id=scenario_session.current;
game_runtime_flags.id=scenario_session.current;
dialogue_init_script_state(0);dialogue_script_state.mode=7;
libc_copy_bytes((u8*)&scenario_session+0xA0,&a,4);
libc_copy_bytes((u8*)&scenario_session+0xA4,&b,4);
dialogue_sync_slot_records_to_session();
libc_copy_bytes((u8*)&dialogue_script_state+0x95C,asset_shared_scratch,0x2D8);
libc_copy_bytes((u8*)&dialogue_script_state+0x2FC,saved,28);
dialogue_script_state.a=255;dialogue_script_state.b=255;
scene_api[6]();
}else scene_api[7]();
scenario_draw_frame();return 0;
}