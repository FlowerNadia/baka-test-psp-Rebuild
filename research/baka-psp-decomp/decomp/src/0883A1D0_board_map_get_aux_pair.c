extern s32 board_normalize_map_index(s32);extern s32 board_normalize_object_index(s32);
typedef struct __attribute__((packed)) {s32 value;} PackedWord;
extern PackedWord D_0893C158[];
typedef struct {s16 a,b,c,d;} Entry;
typedef struct {Entry entries[8];s32 flags;} Record;
extern Record board_map_object_layouts[];
s32 board_map_get_aux_pair(s32 a){return D_0893C158[board_normalize_map_index(a&255)].value;}
s32 board_map_object_count(s32 a){return board_map_object_layouts[board_normalize_map_index(a&255)].flags&255;}
s32 board_map_object_position(s32 a,s32 b){union{struct{s16 x,y;}h;s32 w;}r; s32 i=board_normalize_map_index(a&255);s32 j=board_normalize_object_index(b&255);Entry *p=&board_map_object_layouts[i].entries[j];r.h.x=p->c;r.h.y=p->d;return r.w;}
extern u8 scenario_session[],board_scene_state[],board_map_data[],board_player_table[];
extern u8 *items_get_or_default(void*,u8);extern s32 board_players_export_cores(void*,void*);
extern s32 board_round_event_export_status(s32,void*),card_draw_export_id_list(s32,void*);
extern s32 libc_copy_bytes(void*,void*,s32);
void board_save_to_scenario_session(void){u8 *p=board_scene_state,*q=scenario_session,*v=board_player_table;q[0x2d]=items_get_or_default(v,p[0x46])[9];q[0xe]=19;libc_copy_bytes(q+0x840,p+0x44,8);board_players_export_cores(v,q+0x848);board_round_event_export_status(*(s32*)(p+0x58),q+0xd98);libc_copy_bytes(q+0x898,board_map_data+0x10,0x500);card_draw_export_id_list(*(s32*)(p+0x128),q+0x81c);}