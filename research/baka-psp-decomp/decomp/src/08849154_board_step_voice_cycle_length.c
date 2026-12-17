typedef struct {s32 a;union{s32 b;u8 bytes[4];};s32 c,d,e;f32 x,y;s32 f,g,h;} Record;
extern s32 board_neighbor_at(u8,s32),board_random_exit_slot(u8,u8);
extern s32 board_step_voice_break_required(s32,Record*);
extern void board_player_relocate(Record*,s32);
s32 board_step_voice_cycle_length(s32 arg0,Record *arg1,u8 n){
 Record local=*arg1; s32 remaining=(u8)(n-1);s32 count=1;s32 d;
 while(remaining>0){
 if(board_step_voice_break_required(arg0,&local))break;
 {s32 t=board_random_exit_slot(local.bytes[1],local.bytes[2]);t=board_neighbor_at(local.bytes[1],t);board_player_relocate(&local,t);}
 count=(u8)(count+1);remaining=(u8)(remaining-1);
 }
 if(count>=7){
 d=6;while(d>0){if(count%d==0){count=d;break;}d=(u8)(d-1);}
 }
 return count;
}