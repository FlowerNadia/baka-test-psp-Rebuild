typedef struct {u8 pad[9];u8 id;} Item;
typedef struct {u8 pad[40];Item *item;} Unit;
typedef struct {u8 pad[3];u8 b3;u8 b4;u8 id;u8 p6[22];u8 b1c;u8 p1d[8];u8 b25;u8 p26[526];Item *p234;u8 p238[56];Item *p270;u8 p274[33];u8 b295;u16 timer;} State;
extern State D_08B0FEF8;
extern s32 battle_get_depleted_side(void);
extern Unit *battle_get_fighter(u8);
extern u8 battle_opposite_side(u8);
extern void sound_play_rotating_effect(s32),board_play_voice_unless_skipping(s32,u8),battle_start_outcome_popup(u8,s32),battle_start_outcome4_portraits(void),battle_set_attack_poses(void),battle_init_non_damage_banner(void);
s32 battle_begin_outcome(s32 arg){
 s32 n=arg&255; s32 r;
 switch(n){
 case 1:{s32 one;
 r=battle_get_depleted_side();
 if(r==0)board_play_voice_unless_skipping(58,D_08B0FEF8.p270->id);
 else if(r==(one=1))board_play_voice_unless_skipping(58,D_08B0FEF8.p234->id);
 else board_play_voice_unless_skipping(56,battle_get_fighter(D_08B0FEF8.id)->item->id);
 sound_play_rotating_effect(37);battle_set_attack_poses();D_08B0FEF8.b3=1;battle_start_outcome_popup(D_08B0FEF8.id,1);
 D_08B0FEF8.b1c=1;D_08B0FEF8.b295=1;D_08B0FEF8.timer=70;return 13;
 }
 case 2:
 board_play_voice_unless_skipping(54,battle_get_fighter(D_08B0FEF8.id)->item->id);
 battle_init_non_damage_banner();battle_set_attack_poses();battle_start_outcome_popup(D_08B0FEF8.id,2);D_08B0FEF8.b25=0;return 11;
 case 3:
 board_play_voice_unless_skipping(55,battle_get_fighter(battle_opposite_side(D_08B0FEF8.id))->item->id);
 battle_init_non_damage_banner();battle_set_attack_poses();battle_start_outcome_popup(D_08B0FEF8.id,3);D_08B0FEF8.b25=0;return 12;
 case 4:{s32 one;
 r=battle_get_depleted_side();one=1;
 if(r==0)board_play_voice_unless_skipping(58,D_08B0FEF8.p270->id);
 else if(r==1)board_play_voice_unless_skipping(58,D_08B0FEF8.p234->id);
 else board_play_voice_unless_skipping(57,battle_get_fighter(D_08B0FEF8.id)->item->id);
 sound_play_rotating_effect(36);battle_start_outcome4_portraits();battle_set_attack_poses();battle_start_outcome_popup(D_08B0FEF8.id,4);
 D_08B0FEF8.b1c=1;D_08B0FEF8.b295=1;D_08B0FEF8.timer=70;return 14;
 }
 default:return 255;
 }
}