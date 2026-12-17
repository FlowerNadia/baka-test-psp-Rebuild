typedef struct {s32 a,b,c,d,e;float x,y;s32 f,g,h;} Entry;
typedef struct {u8 count;u8 pad[3];Entry entries[1];} List;
extern struct {u8 pad[0xd9c];u8 ids[100];} scenario_session;
extern void board_players_clear_count(List*);
extern void board_player_reset(Entry*);
extern void board_player_init(Entry*,u8,u8);
extern void board_player_update_flags(Entry*,s32,s32);
extern void board_player_set_cpu_control(Entry*,s32);
void board_players_init(List *p,u8 n){
 Entry tmp;s32 i;
 board_players_clear_count(p);board_player_reset(&tmp);
 p->count=n;
 for(i=0;i<p->count;i++){
 board_player_init(&tmp,i,scenario_session.ids[i]);
 board_player_update_flags(&tmp,1,1);
 board_player_set_cpu_control(&tmp,1);
 p->entries[i]=tmp;
 }
}