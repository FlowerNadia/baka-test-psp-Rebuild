typedef struct {u8 pad[0x865];u8 state,sub;u8 gap[9];u8 a;s8 b,c;u8 gap2[2];u8 next;} StateB;
typedef struct {u8 pad[0x10];s8 b,c;u8 gap,a;} SharedB;
extern StateB savedata_work;extern SharedB game_runtime_flags;
extern s32 sprite_dialog_poll(void),save_restore_selected_slot(void),save_menu_restore_check_stub(void);
extern void sound_play_rotating_effect(s32);
void save_menu_wait_load_notice(void){if(sprite_dialog_poll()==1){savedata_work.next=255;savedata_work.state=18;}}
void save_menu_confirm_overwrite_tick(void){s32 n=sprite_dialog_poll();if(n==1){savedata_work.next=7;savedata_work.state=10;}else if(n==2){savedata_work.next=255;savedata_work.state=5;return;}}
void save_menu_wait_save_notice(void){if(sprite_dialog_poll()==1){savedata_work.next=255;savedata_work.state=5;}}
void save_menu_restore_slot_tick(void){s32 a=save_restore_selected_slot();if(a+save_menu_restore_check_stub()>=2){savedata_work.next=14;savedata_work.state=8;sound_play_rotating_effect(0);game_runtime_flags.a=savedata_work.a;game_runtime_flags.b=savedata_work.b;game_runtime_flags.c=savedata_work.c;}else{savedata_work.next=16;savedata_work.state=16;savedata_work.sub=5;}}
